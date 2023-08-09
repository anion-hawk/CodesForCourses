package server;

public class UserFile {
	private final String id;
	private final String name;
	private final long size;
	private String path;
	private final User owner;

	public UserFile(String id, String name, long size, User owner) {
		this.id = id;
		this.name = name;
		this.size = size;
		this.owner = owner;

	}

	public String getId() {
		return id;
	}

	public String getName() {
		return name;
	}

	public long getSize() {
		return size;
	}

	public String getPath() {
		return path;
	}

	public void setPath(String path) {
		this.path = path;
	}

	public User getOwner() {
		return owner;
	}
}
