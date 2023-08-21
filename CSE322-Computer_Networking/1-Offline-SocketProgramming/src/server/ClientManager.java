package server;

import util.Status;

import java.io.*;
import java.net.Socket;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedList;
import java.util.Set;

import static java.lang.Long.min;
import static java.lang.Math.random;

public class ClientManager extends Thread {

	private static final long MAX_BUFFER_SIZE = 10 * 1024 * 1024;
	private static final long MIN_CHUNK_SIZE = 10 * 1024;
	private static final long MAX_CHUNK_SIZE = 100 * 1024;

	private static int activeConnections = 0;

	private static long bufferSize = 0;

	private static HashMap<String, User> userList = new HashMap<>();
	private static HashSet<String> usersOnline = new HashSet<>();
	private static HashMap<String, UserFile> fileList = new HashMap<>();
	private static HashSet<String> publicFiles = new HashSet<>();
	private static HashMap<String, Request> requestList = new HashMap<>();
	private static HashMap<String, Message> messageList = new HashMap<>();

	private User user;
	private Socket connection;
	private ObjectInputStream inputStream;
	private ObjectOutputStream outputStream;


	public ClientManager(Socket connection) {
		this.connection = connection;
		activeConnections++;
	}

	@Override
	public void run() {
		int option;
		try {
			outputStream = new ObjectOutputStream(connection.getOutputStream());
			inputStream = new ObjectInputStream(connection.getInputStream());

			outputStream.writeObject("Connected to server");
			do {
				option = (int) inputStream.readObject();
				if (option == Status.LOGIN) {
					handleLogin();
					handleClient();
				}
			} while (option != Status.DISCONNECT);

		} catch (IOException | ClassNotFoundException e) {
			System.out.println(e.getMessage());
		}

		handleDisconnect();
	}

	private synchronized void handleDisconnect() {
		if (user != null) {
			usersOnline.remove(user.getUsername());
			user = null;
			threadPrint("CLIENT DISCONNECTED");
		}
		activeConnections--;

	}

	private void handleClient() throws IOException, ClassNotFoundException {
		if (user == null) return;
		int option;
		while (true) {
			outputStream.writeObject(user.unreadMessages().size());
			option = (int) inputStream.readObject();
			if (option == Status.LOGOUT) {
				handleLogout();
				return;
			} else if (option == Status.USER_LIST) {
				sendUserList();
			} else if (option == Status.MY_FILES) {
				sendMyFiles();
				option = (int) inputStream.readObject();
				if (option == Status.DOWNLOAD) handleDownload();
			} else if (option == Status.PUBLIC_FILES) {
				sendPublicFiles();
				option = (int) inputStream.readObject();
				if (option == Status.DOWNLOAD) handleDownload();
			} else if (option == Status.NEW_REQUEST) {
				handleNewRequest();
			} else if (option == Status.MESSAGES) {
				handleMessages();
			} else if (option == Status.UPLOAD) {
				handleUpload();
			}
		}
	}

	private void handleMessages() throws IOException, ClassNotFoundException {
		outputStream.writeObject(user.unreadMessages().size());

		int status = (int) inputStream.readObject();
		if (status == Status.UNREAD_MESSAGES)
			showMessages(user.unreadMessages(), "UNREAD MESSAGES");
		else if (status == Status.ALL_MESSAGES) {
			showMessages(user.allMessages(), "ALL MESSAGES");
		}
	}

	private void showMessages(LinkedList<String> messageIdList, String header) throws IOException {
		StringBuilder messages = new StringBuilder("===  " + header + "  ===\n");
		for (String messageId : messageIdList)
			messages.append(messageList.get(messageId)).append("\n");
		outputStream.writeObject(messages.toString());
		user.unreadMessages().clear();
		threadPrint(header + " ACCESSED");
	}

	private void handleNewRequest() throws IOException, ClassNotFoundException {
		if (user == null) return;
		String requestBody = (String) inputStream.readObject();
		String requestId = createRequestId();
		Request request = new Request(requestId, requestBody, user);
		requestList.put(requestId, request);
		broadcast_message(request);
		outputStream.writeObject(Status.REQUEST_CREATED);
		threadPrint(requestId + " CREATED");
	}

	private void broadcast_message(Request request) {
		String messageId = createMessageId();
		String messageBody = "\tRequest: " + request;
		Message message = new Message(messageId, messageBody, user);
		messageList.put(messageId, message);
		for (User receiver : userList.values()) {
			if (user != receiver)
				sendMessage(messageId, receiver);
		}
		threadPrint(messageId + " BROADCAST SUCCESSFUL");
	}

	private void sendMessage(String messageId, User receiver) {
		receiver.unreadMessages().add(messageId);
		receiver.allMessages().add(messageId);
		threadPrint("MESSAGE SENT TO " + receiver.getUsername());
	}

	private void sendPublicFiles() throws IOException {
		if (user == null) return;

		StringBuilder list = new StringBuilder("=== PUBLIC FILES ===\n\t");
		for (String fileId : publicFiles) {
			list.append(fileId).append("  -  ").append(fileList.get(fileId).getName()).
				append("  -  ").append(fileList.get(fileId).getOwner()).append("\n\t");
		}
		outputStream.writeObject(list.toString());
		threadPrint("PUBLIC FILE LIST SENT");
	}

	private void handleDownload() throws IOException {
		if (user == null) return;
		try {
			String fileId = (String) inputStream.readObject();
			if (!user.files().contains(fileId) && !publicFiles.contains(fileId)) {
				outputStream.writeObject(Status.UNAUTHORIZED);
				return;
			}

			UserFile fileRecord = fileList.get(fileId);
			long chunkSize = MAX_CHUNK_SIZE;

			outputStream.writeObject(Status.DOWNLOAD_START);
			outputStream.writeObject(fileRecord.getName());
			outputStream.writeObject(fileRecord.getSize());

			int chunkCount = (int) Math.ceil((double) fileRecord.getSize() / chunkSize);
			long lengthLeft = fileRecord.getSize();

			File file = new File(fileRecord.getPath());
			try (FileInputStream fileIn = new FileInputStream(file)) {
				for (int chunkSent = 0; chunkSent < chunkCount; chunkSent++) {
					byte[] buffer = new byte[(int) min(chunkSize, lengthLeft)];
					if (fileIn.read(buffer) == -1) break;
					outputStream.writeObject(Status.PACKET_SENT);
					outputStream.writeObject(buffer);
					outputStream.reset();
					lengthLeft -= buffer.length;
					Thread.sleep(1000);
				}
				outputStream.writeObject(Status.UPLOAD_COMPLETE);
			}
			threadPrint(fileId + " DOWNLOADED");
		} catch (IOException | ClassNotFoundException | InterruptedException e) {
			System.out.println(e);
			outputStream.writeObject(Status.DOWNLOAD_ERROR);
		}
	}

	private synchronized void handleUpload() throws IOException, ClassNotFoundException {
		if (user == null) return;

		String filename = (String) inputStream.readObject();
		long filesize = (long) inputStream.readObject();
		if (filesize + bufferSize > MAX_BUFFER_SIZE) {
			outputStream.writeObject(Status.BUFFER_FULL);
			return;
		}
		bufferSize += filesize;
		String fileId = createFileId();
		long chunkSize = (long) get_random_int((int) MIN_CHUNK_SIZE, (int) MAX_CHUNK_SIZE);

		outputStream.writeObject(Status.START_UPLOAD);
		outputStream.writeObject(fileId);
		outputStream.writeObject(chunkSize);

		boolean isPublic = (boolean) inputStream.readObject();
		int replyStatus = (int) inputStream.readObject();
		String requestId = "";
		if (replyStatus == Status.REQUEST_REPLY) {
			while (true) {
				requestId = (String) inputStream.readObject();
				if (requestList.containsKey(requestId)) {
					replyStatus = Status.REQUEST_VERIFIED;
					outputStream.writeObject(replyStatus);
					break;
				}
				outputStream.writeObject(replyStatus);
			}
			isPublic = true;
		}

		String filepath = FileServer.serverPath + "/" + user.getUsername() + "/" + (isPublic ? "public" : "private") + "/" + filename;
		File file = new File(filepath);
		long sizeLeft = filesize;
		int status = Status.START_UPLOAD;
		try (FileOutputStream fileOut = new FileOutputStream(file)) {
			while ((status = (int) inputStream.readObject()) == Status.PACKET_SENT) {
				byte[] buffer = (byte[]) inputStream.readObject();
				fileOut.write(buffer);
				sizeLeft -= buffer.length;
//				Thread.sleep(30500);    // timeout check
				outputStream.writeObject(Status.ACKNOWLEDGED);
			}
			fileOut.flush();
		} catch (Exception e) {
			file.delete();
		}

		boolean file_received = status == Status.UPLOAD_COMPLETE && sizeLeft == 0; //add output filesize == actual file size
		bufferSize -= filesize;
		if (!file_received) {
			outputStream.writeObject(Status.UPLOAD_ERROR);
			file.delete();
			threadPrint("UPLOAD ERROR");
			return;
		}
		outputStream.writeObject(Status.DOWNLOAD_COMPLETE);
		UserFile userFile = new UserFile(fileId, filename, filesize, user);
		userFile.setPath(filepath);
		fileList.put(fileId, userFile);
		user.files().add(fileId);
		if (isPublic) publicFiles.add(fileId);
		if (replyStatus == Status.REQUEST_VERIFIED) {
			String messageBody = "File " + fileId + " uploaded in response to Request:\n"
				+ requestList.get(requestId);
			String messageId = createMessageId();
			Message message = new Message(messageId, messageBody, user);
			messageList.put(messageId, message);
			sendMessage(messageId, requestList.get(requestId).getOwner());
		}
		threadPrint(fileId + " UPLOADED");

	}

	private void sendMyFiles() throws IOException {
		if (user == null) return;
		Set<String> userFiles = user.files();

		StringBuilder publicList = new StringBuilder("=== PUBLIC FILES ===\n\t");
		StringBuilder privateList = new StringBuilder("\n=== PRIVATE FILES ===\n\t");
		for (String fileId : userFiles) {
			if (publicFiles.contains(fileId))
				publicList.append(fileId).append("  -  ").append(fileList.get(fileId).getName()).append("\n\t");
			else
				privateList.append(fileId).append("  -  ").append(fileList.get(fileId).getName()).append("\n\t");
		}
		String list = publicList + "\n" + privateList;
		outputStream.writeObject(list);
		threadPrint("USER FILE LIST SENT");
	}

	private void sendUserList() throws IOException {
		Set<String> usernames = userList.keySet();
		//usernames.removeAll(onlineUsernames);

		StringBuilder list = new StringBuilder("=== ONLINE USERS ===\n\t");
		for (String username : usersOnline)
			list.append(username).append("\n\t");
		list.append("\n=== OFFLINE USERS ===\n\t");
		for (String username : usernames)
			if (!usersOnline.contains(username)) list.append(username).append("\n\t");
		threadPrint("USER LIST SENT");
		outputStream.writeObject(list.toString());
	}

	private synchronized void handleLogin() throws IOException, ClassNotFoundException {
		String username;
		do {
			username = (String) inputStream.readObject();
			if (usersOnline.contains(username)) outputStream.writeObject(Status.LOGIN_FAILURE);
			else {
				if (!userList.containsKey(username)) userList.put(username, new User(username));
				user = userList.get(username);
			}
		} while (usersOnline.contains(username));
		usersOnline.add(username);
		threadPrint("LOGGED IN");
		outputStream.writeObject(Status.LOGIN_SUCCESS);
	}

	private synchronized void handleLogout() throws IOException, ClassNotFoundException {
		if (user != null) {
			String username = user.getUsername();
			usersOnline.remove(username);
			threadPrint("LOGGED OUT");
			user = null;
		}
		outputStream.writeObject(Status.LOGOUT_SUCCESS);
	}



	public static void printStatus() {
		System.out.println("Active Connections: " + activeConnections);
		System.out.println("Users Online: " + usersOnline.size());
		System.out.println("Waiting for connections...\n");
	}

	private static synchronized String createMessageId() {
		String id;
		do {
			id = "M" + get_random_int(1000, 9999);
		} while (messageList.containsKey(id));
		return id;
	}

	private static synchronized String createFileId() {
		String id;
		do {
			id = "F" + get_random_int(1000, 9999);
		} while (fileList.containsKey(id));
		return id;
	}

	private static synchronized String createRequestId() {
		String id;
		do {
			id = "R" + get_random_int(1000, 9999);
		} while (requestList.containsKey(id));
		return id;
	}


	private static int get_random_int(int min, int max) {
		return (int) (random() * (max - min + 1)) + min;
	}


	private void threadPrint(String message) {
		String username = (user == null)? "guest" : user.toString();
		System.out.println(username + " :  " + message);
	}
}
