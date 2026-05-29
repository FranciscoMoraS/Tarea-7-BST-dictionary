#pragma once

#include <iostream>
#include "Dictionary.h"
#include "BSTree.h"
#include "Pair.h"
#include "List.h"

template <typename K, typename V>
class BSTDictionary{
private:
	BSTree<Pair<K, V>>* arbolito;
	
	bool findKey(K key, List<Pair<K,V>>* pairs) {
		for (pairs->goToStart(); !pairs->atEnd(); pairs->next()) {
			Pair<K, V> p = pairs->getElement();
			if (key == p.key)
				return true;
		}
		return false;
	}
public:
	BSTDictionary() {
		arbolito = new BSTree<Pair<K, V>>();
	}
	~BSTDictionary() {
		delete arbolito;
	}
	void insert(K key, V value) {
		arbolito->insert(Pair<K, V>(key, value));
	}
	V remove(K key) {
		List <Pair<K, V>>* elementos = arbolito->getElements();
		if (!findKey(key, elementos))
			throw runtime_error("La llave no existe en el diccionario");
		for (elementos->goToStart(); !elementos->atEnd(); elementos->next()) {
			Pair<K, V> p = pairs->getElement();
			if (key == p.key) {
				arbolito->remove(p);
				return p.value;
			}
		}
	}
	V getValue(K key) {
		List <Pair<K, V>>* elementos = arbolito->getElements();
		if (!findKey(key, elementos))
			throw runtime_error("Elemento no encontrado");
		for (elementos->goToStart(); !elementos->atEnd(); elementos->next()) {
			Pair<K, V> p = pairs->getElement();
			if (key == p.key) {
				return p.value;
			}
		}
	}
	void setValue(K key, V value) {
		
	}

};

