#pragma once
struct node {
	int elem;
	node* left;
	node* right;
	node* parent;
	
	node(int e) : elem(e), left(nullptr), right(nullptr), parent(nullptr) {}
	node(int e, node* p) : elem(e), left(nullptr), right(nullptr), parent(p) {}
};