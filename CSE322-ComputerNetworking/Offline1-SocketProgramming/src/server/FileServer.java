package server;

import java.io.IOException;
import java.net.ServerSocket;
import java.net.Socket;
import java.io.File;

public class FileServer {
	public static final String serverPath = "./server";

	public static void main(String[] args) throws IOException {

		initServerDirectory();

		ServerSocket socket = new ServerSocket(6666);
		System.out.println("Server is online...\n");

		Thread counter = new ConnectionCounter();
		counter.start();
		while (true) {
			Socket connection = socket.accept();
			System.out.println("Connection established");

			// open thread
			Thread clientManager = new ClientManager(connection);
			clientManager.start();
		}
	}

	private static void initServerDirectory() {
		File directory = new File(serverPath);

		if (!clearDirectory(directory))
			directory.mkdirs();

		System.out.println("Server directory is created");
	}

	private static boolean clearDirectory(File directory) {
		if (!directory.exists() || !directory.isDirectory())
			return false;

		File[] files = directory.listFiles();
		if (files != null) {
			for (File file : files) {
				if (file.isDirectory())
					clearDirectory(file); // Recursively clear subdirectories
				file.delete(); // Delete the file or empty directory
			}
		}

		return true;
	}
}
