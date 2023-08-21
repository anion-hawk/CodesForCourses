package server;

public class ConnectionCounter extends Thread {
	@Override
	public void run() {
		while (true){
			System.out.println("\nSERVER: ");
			ClientManager.printStatus();
			System.out.println();
			try {
				Thread.sleep(30000);
			} catch (InterruptedException e) {
				System.out.println(e);
			}
		}

	}
}
