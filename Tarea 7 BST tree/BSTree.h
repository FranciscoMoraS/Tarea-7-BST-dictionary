#pragma once
#include <iostream>
#include "BSTNode.h"
#include "List.h"
#include "linkedList.h"


using std::cout;

template<typename E>
class BSTree
{
private:
	BSTNode<E>* root;
	int size; 


	BSTNode<E>* insertAuxiliar(BSTNode<E>* current, E element) {
		if (current == nullptr) {
			return new BSTNode<E>(element);
		}
		if (element == current->element)
			throw runtime_error("El elemento está duplicado.");
		if (element < current->element) {
			current->left = insertAuxiliar(current->left, element);
		}
		else {
			current->right = insertAuxiliar(current->right, element);
		}

		return current;
	}

	E findAux(BSTNode<E>* current, E element) {
		
		if (current == nullptr)
			throw runtime_error("Element not found.");
		if (current->element == element)
			return current->element;
		if (element < current->element) {
			return findAux(current->left, element);
		}
		else {
			return findAux(current->right, element);
		}
	}
	BSTNode<E>* removeAux(BSTNode<E>* current, E element, E* result) {
		if (current == nullptr)
			throw runtime_error("Element not in tree.");
		if (element < current->element) {
			current->left = removeAux(current->left, element, result);
			return current;
		}
		else {
			current->right = removeAux(current->right, element, result);
			return current;
		}
		result = current->element;
		if (current->childrenCount() == 0) {
			delete current;
			return nullptr;
		}
		if (current->childrenCount() == 1) {
			BSTNode<E>* temp = current->onlyChild();
			delete current;
			return temp;
		}
		BSTNode<E>* succesor = getSuccesor(current);
		swap(succesor, current);
		current->right = removeAux(current->right, element, result);
		return current;
	}
	BSTNode<E>* getSuccesor(BSTNode<E>* current) {
		BSTNode<E>* temp = current->right;
		while (temp->left != nullptr) {
			temp = temp->left;
		}
		return temp;
	}
	void swap(BSTNode<E>* n1, BSTNode<E>* n2) {
		E temp = n1->element;
		n1->element = n2->element;
		n2->element = temp;
	}
	void clearAux(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		clearAux(current->left);
		clearAux(current->right);
		delete current;
	}
	void getElementsAux(BSTNode<E>* current, List<E>* list) {
		if (current == nullptr)
			return;
		getElementsAux(current->left, list);
		list->append(current->element);
		getElementsAux(current->right, list);
	}
	void printAux(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		cout << " ( ";
		printAux(current->left);
		cout << current->element;
		printAux(current->right);
		cout << " ) ";
	}
	int height(BSTNode<E>* current) {
		if (current == nullptr)
			return 0;
		int lh = height(current->left);
		int rh = height(current->right);
		return (lh > rh ? lh : rh) + 1;
	}
public:
	BSTree() {
		root = nullptr;
		size = 0;
	}
	~BSTree() {
		clear();
	}
	void insert(E element) { 
		root = insertAuxiliar(root, element);
		size++;
	}
	E find(E element) {
		
		BSTNode<E>* current = root;
		while (current != nullptr) {
			if (current == element)
				return current->element;
			if (element < current->element) {
				current = current->left;
			}
			else {
				current = current->right;
			}
		}
		throw runtime_error("Element not found.");
	}
	E remove(E element) {
		E result;
		root= removeAux(root, element, &result);
		return result;
	}
	bool contains(E element) {
		BSTNode<E>* current = root;
		while (current != nullptr) {
			if (current == element)
				return true;
			if (element < current->element) {
				current = current->left;
			}
			else {
				current = current->right;
			}
		}
		return false; 
	}
	void clear() {
		clearAux(root);
		root = nullptr;
		size = 0;
	}
	List<E>* getElements() {
		List<E> list = new linkedList<E>;
		return list;
	}
	int getSize(){
		return size;
	}
	bool isEmpty() {
		return size == 0;
	}
	void print() {
		printAux(root);
	}
	int getHeight() {
		return height(root);
	}

	
};

