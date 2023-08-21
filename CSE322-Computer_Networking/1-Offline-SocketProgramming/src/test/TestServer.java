package test;

import java.io.*;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.HashMap;
import java.util.Map;
import java.util.Random;

public class TestServer {
	private static final int MAX_BUFFER_SIZE = 1048576; // 1 MB
	private static final int MIN_CHUNK_SIZE = 10240; // 10 KB
	private static final int MAX_CHUNK_SIZE = 102400; // 100 KB

	private static Map<String, FileInfo> fileMap = new HashMap<>();

	public static void main(String[] args) {
		try {
			ServerSocket serverSocket = new ServerSocket(8888);
			System.out.println("Server started. Listening on port 8888...");

			while (true) {
				Socket clientSocket = serverSocket.accept();
				Thread clientThread = new Thread(new ClientHandler(clientSocket));
				clientThread.start();
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
	}

	private static class ClientHandler implements Runnable {
		private Socket clientSocket;
		private BufferedReader reader;
		private PrintWriter writer;

		public ClientHandler(Socket clientSocket) {
			this.clientSocket = clientSocket;
		}

		@Override
		public void run() {
			try {
				reader = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));
				writer = new PrintWriter(clientSocket.getOutputStream(), true);

				// Receive file name and file size from the client
				String fileName = reader.readLine();
				long fileSize = Long.parseLong(reader.readLine());

				// Check if the transmission is allowed based on buffer size
				if (!isTransmissionAllowed(fileSize)) {
					writer.println("Transmission not allowed. Maximum buffer size exceeded.");
					return;
				}

				// Generate chunk size and file ID
				int chunkSize = generateRandomChunkSize();
				String fileID = generateFileID();

				// Send confirmation message with chunk size and file ID
				writer.println(chunkSize);
				writer.println(fileID);

				// Store file information
				FileInfo fileInfo = new FileInfo(fileName, fileSize);
				fileMap.put(fileID, fileInfo);

				// Receive and handle chunks
				int chunkCount = (int) Math.ceil((double) fileSize / chunkSize);
				for (int i = 0; i < chunkCount; i++) {
					receiveChunk(fileID, i);
				}

				// Check file size and send response
				if (fileMap.containsKey(fileID) && fileMap.get(fileID).isCompleted()) {
					if (fileMap.get(fileID).getTotalSize() == fileSize) {
						writer.println("File upload successful.");
					} else {
						writer.println("File upload failed. Incomplete file received.");
						deleteChunks(fileID);
					}
				}
			} catch (IOException e) {
				e.printStackTrace();
			} finally {
				try {
					if (reader != null) reader.close();
					if (writer != null) writer.close();
					clientSocket.close();
				} catch (IOException e) {
					e.printStackTrace();
				}
			}
		}

		private void receiveChunk(String fileID, int chunkIndex) throws IOException {
			OutputStream outputStream = null;
			InputStream inputStream = null;

			try {
				outputStream = new FileOutputStream(fileID + "_" + chunkIndex);
				inputStream = clientSocket.getInputStream();

				byte[] buffer = new byte[4096];
				int bytesRead;
				while ((bytesRead = inputStream.read(buffer)) != -1) {
					outputStream.write(buffer, 0, bytesRead);
					if (((FileOutputStream) outputStream).getChannel().size() == fileMap.get(fileID).getChunkSize(chunkIndex)) {
						break;
					}
				}
				outputStream.flush();

				// Send acknowledgement
				writer.println("ACK");
			} catch (IOException e) {
				e.printStackTrace();
			} finally {
				if (outputStream != null) outputStream.close();
				if (inputStream != null) inputStream.close();
			}
		}

		private boolean isTransmissionAllowed(long fileSize) {
			long totalSize = getTotalBufferSize() + fileSize;
			return totalSize <= MAX_BUFFER_SIZE;
		}

		private long getTotalBufferSize() {
			long totalSize = 0;
			for (FileInfo fileInfo : fileMap.values()) {
				totalSize += fileInfo.getTotalSize();
			}
			return totalSize;
		}

		private int generateRandomChunkSize() {
			return new Random().nextInt(MAX_CHUNK_SIZE - MIN_CHUNK_SIZE + 1) + MIN_CHUNK_SIZE;
		}

		private String generateFileID() {
			return String.valueOf(System.currentTimeMillis());
		}

		private void deleteChunks(String fileID) {
			for (int i = 0; i < fileMap.get(fileID).getChunkCount(); i++) {
				File chunkFile = new File(fileID + "_" + i);
				if (chunkFile.exists()) {
					chunkFile.delete();
				}
			}
			fileMap.remove(fileID);
		}
	}

	private static class FileInfo {
		private String fileName;
		private long totalSize;
		private int chunkSize;
		private int chunkCount;

		public FileInfo(String fileName, long totalSize) {
			this.fileName = fileName;
			this.totalSize = totalSize;
			this.chunkSize = 0;
			this.chunkCount = (int) Math.ceil((double) totalSize / chunkSize);
		}

		public String getFileName() {
			return fileName;
		}

		public long getTotalSize() {
			return totalSize;
		}

		public int getChunkSize(int chunkIndex) {
			if (chunkIndex < chunkCount - 1) {
				return chunkSize;
			} else {
				return (int) (totalSize % chunkSize);
			}
		}

		public int getChunkCount() {
			return chunkCount;
		}

		public boolean isCompleted() {
			return chunkCount > 0 && chunkSize > 0 && chunkSize * chunkCount >= totalSize;
		}
	}
}
