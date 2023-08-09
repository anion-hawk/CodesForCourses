package server;

public class Request {
	private final String id;
	private final String body;
	private final User owner;


	public Request(String id, String body, User owner) {
		this.id = id;
		this.body = body;
		this.owner = owner;
	}

	public String getId() {
		return id;
	}

	public String getBody() {
		return body;
	}

	public User getOwner() {
		return owner;
	}

	@Override
	public String toString() {
		return id + "  -  " + owner + "\n\t\t\t" + body + "\n";
	}
}
