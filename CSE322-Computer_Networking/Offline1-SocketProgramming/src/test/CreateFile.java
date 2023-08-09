package test;

import java.io.File;

public class CreateFile {
	public static void main(String[] args) {
		String path = "./server/abc";

		File directory = new File(path);

		if (directory.mkdirs()) {
			System.out.println("Folder created successfully.");
		} else {
			System.out.println("Failed to create the folder.");
		}
	}
}
