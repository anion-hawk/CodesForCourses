package test;

public class ActiveThreadManager {
	public static void main(String[] args) {
		ThreadGroup threadGroup = Thread.currentThread().getThreadGroup();

		while (threadGroup.getParent() != null) {
			threadGroup = threadGroup.getParent();
		}

		while (true) {
			Thread[] threads = new Thread[threadGroup.activeCount()];
			threadGroup.enumerate(threads);

			int activeThreadCount = 0;
			for (Thread thread : threads) {
				if (thread != null && thread.isAlive() && thread != Thread.currentThread()) {
					activeThreadCount++;
				}
			}

			System.out.println("Number of active threads: " + activeThreadCount);

			try {
				Thread.sleep(1000); // Adjust the delay (in milliseconds) as needed
			} catch (InterruptedException e) {
				e.printStackTrace();
			}
		}
	}
}
