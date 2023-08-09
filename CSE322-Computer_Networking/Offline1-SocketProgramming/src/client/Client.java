package client;

import util.Status;

import java.io.*;
import java.net.Socket;
import java.net.SocketTimeoutException;
import java.util.Scanner;

import static java.lang.Long.min;

public class Client {
	private static final int TIMEOUT_MS = 30000;
	private static final String clientDirectory = "./client";
	private static final String[] LoginMenuItems = {"Login", "Quit"};
	public static final int[] LoginCodes = {Status.LOGIN, Status.DISCONNECT};
	private static final String[] ClientMenuItems = {"User List", "My Files", "Public Files",
		"Create Request", "My Messages", "Upload a New File", "Logout"};
	public static final int[] ClientCodes = {Status.USER_LIST, Status.MY_FILES, Status.PUBLIC_FILES,
		Status.NEW_REQUEST, Status.MESSAGES, Status.UPLOAD, Status.LOGOUT};

	private static final String[] FileMenuItems = {"Download a File", "Main Menu"};
	public static final int[] FileMenuCodes = {Status.DOWNLOAD, Status.BACK};

	private static final String[] MessageMenuItems = {"Unread Messages", "All Messages", "Main Menu"};
	public static final int[] MessageMenuCodes = {Status.UNREAD_MESSAGES, Status.ALL_MESSAGES, Status.BACK};

	private static String username = "";
	private static Socket socket;
	private static ObjectInputStream inputStream;
	private static ObjectOutputStream outputStream;
	private static Scanner scanner;

	private static int status;

	public static void main(String[] args) {
		scanner = new Scanner(System.in);
		try {
			socket = new Socket("localhost", 6666);
			inputStream = new ObjectInputStream(socket.getInputStream());
			outputStream = new ObjectOutputStream(socket.getOutputStream());

			String message = (String) inputStream.readObject();
			System.out.println(message);
			loginMenu();
			if (inputStream !=null) inputStream.close();
			if (outputStream != null) outputStream.close();

		} catch (IOException | ClassNotFoundException e) {
			System.out.println(e.getMessage());
		}
		scanner.close();
	}

	private static void loginMenu() throws IOException, ClassNotFoundException {
		int option;
		do {
			option = get_input(LoginMenuItems, LoginCodes);
			outputStream.writeObject(option);
			if (option == Status.LOGIN && username.equals("")) {
				login();
				clientMenu();
			}
		} while (option != Status.DISCONNECT);
	}

	private static void clientMenu() throws IOException, ClassNotFoundException {
		int option, unreadCount;
		while (true) {
			unreadCount = (int) inputStream.readObject();
			if (unreadCount > 0) System.out.println("\nYOU HAVE "+ unreadCount + " NEW MESSAGES");
			option = get_input(ClientMenuItems, ClientCodes);
			outputStream.writeObject(option);
			if (option == Status.LOGOUT) {
				logout();
				return;
			} else if (option == Status.USER_LIST) {
				String user_list = (String) inputStream.readObject();
				System.out.println(user_list + "\n");
			} else if (option == Status.MY_FILES || option == Status.PUBLIC_FILES) {
				viewFiles();
			} else if (option == Status.NEW_REQUEST) {
				createRequest();
			} else if (option == Status.MESSAGES) {
				viewMessages();
			} else if (option == Status.UPLOAD) {
				uploadFile();
			}
		}
	}

	private static void viewMessages() throws IOException, ClassNotFoundException {
		int unreadCount = (int) inputStream.readObject();
		if (unreadCount > 0) System.out.println("\nYOU HAVE "+ unreadCount + " NEW MESSAGES");
		int option = get_input(MessageMenuItems, MessageMenuCodes);
		outputStream.writeObject(option);
		String messages = (String) inputStream.readObject();
		System.out.println("\n" + messages + "\n");
	}

	private static void createRequest() throws IOException, ClassNotFoundException {
		System.out.print("Enter your message:  ");
		scanner.nextLine();
		String message = scanner.nextLine();
		outputStream.writeObject(message);
		status = (int) inputStream.readObject();
		if (status == Status.REQUEST_CREATED)
			System.out.println("Request created successfully");
	}

	private static void viewFiles() throws IOException, ClassNotFoundException {
		String file_list = (String) inputStream.readObject();
		System.out.println(file_list + "\n");
		int option = get_input(FileMenuItems, FileMenuCodes);
		outputStream.writeObject(option);
		if (option == Status.DOWNLOAD)
			downloadFile();
	}

	private static void downloadFile() {
		System.out.print("Enter id of file:  ");
		String fileId = scanner.next();
		scanner.nextLine();
		try {
			outputStream.writeObject(fileId);
			status = (int) inputStream.readObject();
			if (status == Status.UNAUTHORIZED) {
				System.out.println("Unauthorized to access file or file does not exist");
				return;
			}
			String filename = (String) inputStream.readObject();
			long fileSize = (long) inputStream.readObject();

			String filepath = clientDirectory+ "/" + username + "/downloads/" + filename;
			File file = new File(filepath);
			long sizeLeft = fileSize;
			try (FileOutputStream fileOut = new FileOutputStream(file)) {
				while ((status = (int) inputStream.readObject()) == Status.PACKET_SENT) {
					byte[] buffer = (byte[]) inputStream.readObject();
					fileOut.write(buffer);
					sizeLeft -= buffer.length;
				}
				fileOut.flush();
			} catch (Exception e) {
				file.delete();
			}

			boolean file_received = status == Status.UPLOAD_COMPLETE && sizeLeft == 0; //add output filesize == actual file size
			if (!file_received) {
				System.out.println("Error downloading file");
				file.delete();
				return;
			}
			System.out.println("File downloaded successfully");

		} catch (IOException|ClassNotFoundException e) {
			System.out.println("Error downloading file");
			System.out.println(e);
		}
	}

	private static void uploadFile() throws IOException, ClassNotFoundException {
		String filename;
		long filesize;
		File file;
		while (true) {
			System.out.print("Enter the filename:  ");
			filename = scanner.next();
			scanner.nextLine();
			if (filename.equals("")) continue;
			file = new File(clientDirectory + "/" + username + "/" + filename);
			if (file.exists() && file.isFile()) break;
			System.out.println("File does not exist");
		}
		filesize = file.length();
		outputStream.writeObject(filename);
		outputStream.writeObject(filesize);

		status = (int) inputStream.readObject();
		if (status == Status.BUFFER_FULL) {
			System.out.println("Not enough space in buffer, try again later");
			return;
		}
		String fileId = (String) inputStream.readObject();
		long chunkSize = (long) inputStream.readObject();

		System.out.print("Enter 1 if to make the file public:  ");
		boolean isPublic = scanner.nextInt() == 1;
		outputStream.writeObject(isPublic);

		requestReply();

		int chunkCount = (int) Math.ceil((double) filesize / chunkSize);
		long lengthLeft = filesize;
		socket.setSoTimeout(TIMEOUT_MS);

		try (FileInputStream fileIn = new FileInputStream(file)) {
			for (int chunksSent = 0; chunksSent < chunkCount; chunksSent++) {
				byte[] buffer = new byte[(int) min(chunkSize, lengthLeft)];
				if (fileIn.read(buffer) == -1) break;
				outputStream.writeObject(Status.PACKET_SENT);
				outputStream.writeObject(buffer);
				outputStream.reset();
				status = (int) inputStream.readObject();
				if (status != Status.ACKNOWLEDGED) break;
				lengthLeft -= buffer.length;
				Thread.sleep(1000);
//				Thread.sleep(20000);    // slow upload for multiple simultaneous upload
//				if (chunksSent == 2) break;     // incomplete file
			}
			outputStream.writeObject(Status.UPLOAD_COMPLETE);
		} catch (SocketTimeoutException e) {
			System.out.println("Timeout during upload");
			outputStream.writeObject(Status.TIMEOUT);
		} catch (InterruptedException e) {
			System.out.println(e);
		}

		status = (int) inputStream.readObject();
		if (status == Status.UPLOAD_ERROR)
			System.out.println("Error uploading file");
		else if (status == Status.DOWNLOAD_COMPLETE)
			System.out.println("Upload successful");
	}

	private static void requestReply() throws IOException, ClassNotFoundException {
		System.out.print("Enter 1 if you want to reply to an existing request:");
		int option = scanner.nextInt();
		if (option != 1){
			outputStream.writeObject(Status.NO_REPLY);
			return;
		}
		outputStream.writeObject(Status.REQUEST_REPLY);
		while (true) {
			System.out.print("Enter the request id:  ");
			String requestId = scanner.next();
			scanner.nextLine();
			outputStream.writeObject(requestId);
			status = (int) inputStream.readObject();
			if (status == Status.REQUEST_VERIFIED) break;
			System.out.println("INVALID REQUEST ID");
		}
		System.out.println("REQUEST ID ACCEPTED, FILE WILL BE UPLOADED PUBLICLY");
	}


	private static void logout() throws IOException, ClassNotFoundException {
		status = (int) inputStream.readObject();
		if (status == Status.LOGOUT_SUCCESS) {
			username = "";
			System.out.println("Logout successful");
		}
	}

	private static void login() throws IOException, ClassNotFoundException {
		do {
			System.out.print("Enter username:  ");
			username = scanner.next();
			scanner.nextLine();
			outputStream.writeObject(username);
			status = (int) inputStream.readObject();
			if (status == Status.LOGIN_FAILURE)
				System.out.println("ERROR: User already logged in");
		} while (status != Status.LOGIN_SUCCESS);
		File directory = new File(clientDirectory + "/" + username + "/downloads");
		directory.mkdirs();
		System.out.println("Login successful");
	}


	private static int get_input(String[] menu, int[] codes) {
		int option;
		while (true) {
			System.out.println();
			for (int i = 1; i <= menu.length; i++)
				System.out.println(i + ". " + menu[i - 1]);
			System.out.print("Enter your choice:  ");
			option = scanner.nextInt();
			System.out.println();
			if (option > 0 && option <= menu.length)
				return codes[option - 1];
			System.out.println("Invalid choice, try again...");
		}
	}
}
