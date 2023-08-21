package test;

import server.User;

import java.util.HashMap;
import java.util.HashSet;
import java.util.Set;

public class SetRemove {

	public static void main(String[] args) {
		HashMap<String, User> hashmap = new HashMap<>();
		hashmap.put("abc", new User("abc"));
		hashmap.put("xyz", new User("xyz"));
		Set<String> set1 = hashmap.keySet();
		hashmap.remove("abc");
		Set<String> set2 = hashmap.keySet();

		System.out.println(set1);
		System.out.println(set2);
		set1.removeAll(set2);
		System.out.println(set1);
	}
}
