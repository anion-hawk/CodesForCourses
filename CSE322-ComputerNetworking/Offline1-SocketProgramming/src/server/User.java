package server;

import java.io.File;
import java.util.HashSet;
import java.util.LinkedList;

public class User {
	private final String username;
	private boolean status;

	private HashSet<String> files;
	private LinkedList<String> unreadMessages;
	private LinkedList<String> allMessages;



	public User(String username) {
		this.username = username;
		status = true;
		files = new HashSet<>();
		unreadMessages = new LinkedList<>();
		allMessages = new LinkedList<>();

		File publicDirectory = new File(FileServer.serverPath+"/"+username+"/public");
		publicDirectory.mkdirs();

		File privateDirectory = new File(FileServer.serverPath+"/"+username+"/private");
		privateDirectory.mkdirs();


	}

	public String getUsername() {
		return username;
	}

	public boolean isStatus() {
		return status;
	}

	public void switchStatus() {
		status = !status;
	}

	public HashSet<String> files() {
		return files;
	}

	public LinkedList<String> unreadMessages() {
		return unreadMessages;
	}

	public LinkedList<String> allMessages() {
		return allMessages;
	}

	@Override
	public String toString() {
		return username;
	}
}
