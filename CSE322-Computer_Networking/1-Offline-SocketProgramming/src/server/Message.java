package server;

public class Message {
	private final String id;
	private final String body;
	private final User sender;

	public Message(String id, String messageBody, User sender) {
		this.id = id;
		this.body = messageBody;
		this.sender = sender;
	}

	public String getId() {
		return id;
	}

	public String getBody() {
		return body;
	}

	public User getSender() {
		return sender;
	}

	@Override
	public String toString() {
		return id + "  -  " + sender + "\n\t" + body + "\n";
	}
}
