package test;

import java.io.*;
import java.net.Socket;
import java.net.SocketTimeoutException;

public class TestClient {
	private static final int SERVER_PORT = 8888;
	private static final String SERVER_ADDRESS = "localhost";
	private static final int TIMEOUT_MS = 30000;

	public static void main(String[] args) {
		try {
			Socket socket = new Socket(SERVER_ADDRESS, SERVER_PORT);
			System.out.println("Connected to server.");

			BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
			PrintWriter writer = new PrintWriter(socket.getOutputStream(), true);

			System.out.print("Enter file name: ");
			String fileName = reader.readLine();
			System.out.print("Enter file size in bytes: ");
			long fileSize = Long.parseLong(reader.readLine());

			// Send file name and file size to server
			writer.println(fileName);
			writer.println(fileSize);

			// Receive confirmation message with chunk size and file ID
			int chunkSize = Integer.parseInt(reader.readLine());
			String fileID = reader.readLine();

			// Split file into chunks and send to server
			int chunkCount = (int) Math.ceil((double) fileSize / chunkSize);
			for (int i = 0; i < chunkCount; i++) {
				sendChunk(socket, fileID, fileName, chunkSize, i);
			}

			// Send completion message
			writer.println("COMPLETE");

			// Receive response from server
			String response = reader.readLine();
			System.out.println("Server response: " + response);

			reader.close();
			writer.close();
			socket.close();
			System.out.println("Disconnected from server.");
		} catch (IOException e) {
			e.printStackTrace();
		}
	}

	private static void sendChunk(Socket socket, String fileID, String fileName, int chunkSize, int chunkIndex)
		throws IOException {
		InputStream inputStream = null;
		OutputStream outputStream = null;

		try {
			inputStream = new FileInputStream(fileName);
			outputStream = socket.getOutputStream();

			byte[] buffer = new byte[4096];
			int bytesRead;
			long chunkSizeRemaining = chunkSize;

			// Skip bytes for previous chunks
			long bytesToSkip = chunkIndex * chunkSize;
			if (bytesToSkip > 0) {
				inputStream.skip(bytesToSkip);
			}

			// Read and send the chunk
			while ((bytesRead = inputStream.read(buffer)) != -1) {
				if (bytesRead > chunkSizeRemaining) {
					outputStream.write(buffer, 0, (int) chunkSizeRemaining);
					break;
				} else {
					outputStream.write(buffer, 0, bytesRead);
					chunkSizeRemaining -= bytesRead;
				}
			}
			outputStream.flush();

			// Set socket timeout for acknowledgement
			socket.setSoTimeout(TIMEOUT_MS);

			// Wait for acknowledgement
			BufferedReader reader = new BufferedReader(new InputStreamReader(socket.getInputStream()));
			String ack = reader.readLine();
			if (ack == null || !ack.equals("ACK")) {
				throw new SocketTimeoutException("Acknowledgement not received. Transmission failed.");
			}
		} catch (IOException e) {
			e.printStackTrace();
		} finally {
			if (inputStream != null) inputStream.close();
			if (outputStream != null) outputStream.close();
		}
	}
}
