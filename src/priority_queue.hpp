#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {

template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
	struct Node {
		T data;
		Node *left, *right;
		int dist; // null path length (s-value)
		Node(const T &d) : data(d), left(nullptr), right(nullptr), dist(0) {}
	};

	Node *root;
	size_t sz;
	Compare cmp;

	int get_dist(Node *x) const {
		return x ? x->dist : -1;
	}

	// Merge two leftist heaps. Returns the merged root.
	// Exception safety: if Compare throws, no nodes are modified
	// because pointer assignments only happen after recursive calls return.
	Node *merge_nodes(Node *a, Node *b) {
		if (!a) return b;
		if (!b) return a;
		if (cmp(a->data, b->data)) {
			std::swap(a, b);
		}
		// a is the root (larger value for max-heap)
		a->right = merge_nodes(a->right, b);
		if (get_dist(a->left) < get_dist(a->right)) {
			std::swap(a->left, a->right);
		}
		a->dist = get_dist(a->right) + 1;
		return a;
	}

	Node *copy_nodes(Node *x) {
		if (!x) return nullptr;
		Node *p = new Node(x->data);
		p->left = copy_nodes(x->left);
		p->right = copy_nodes(x->right);
		p->dist = x->dist;
		return p;
	}

	void clear_nodes(Node *x) {
		if (!x) return;
		clear_nodes(x->left);
		clear_nodes(x->right);
		delete x;
	}

public:
	priority_queue() : root(nullptr), sz(0) {}

	priority_queue(const priority_queue &other) : root(nullptr), sz(other.sz) {
		root = copy_nodes(other.root);
	}

	~priority_queue() {
		clear_nodes(root);
	}

	priority_queue &operator=(const priority_queue &other) {
		if (this != &other) {
			clear_nodes(root);
			root = copy_nodes(other.root);
			sz = other.sz;
		}
		return *this;
	}

	const T &top() const {
		if (!root) throw container_is_empty();
		return root->data;
	}

	void push(const T &e) {
		Node *new_node = new Node(e);
		try {
			root = merge_nodes(root, new_node);
			++sz;
		} catch (...) {
			delete new_node;
			throw;
		}
	}

	void pop() {
		if (!root) throw container_is_empty();
		Node *old_root = root;
		try {
			root = merge_nodes(root->left, root->right);
			--sz;
			delete old_root;
		} catch (...) {
			// merge_nodes threw; root still points to old_root
			// since the assignment never happened. Restore sz.
			root = old_root;
			throw;
		}
	}

	size_t size() const {
		return sz;
	}

	bool empty() const {
		return sz == 0;
	}

	void merge(priority_queue &other) {
		if (this == &other) return;
		if (other.empty()) return;

		Node *old_root = root;
		Node *other_root = other.root;
		size_t other_sz = other.sz;

		try {
			root = merge_nodes(root, other.root);
			sz += other.sz;
			other.root = nullptr;
			other.sz = 0;
		} catch (...) {
			root = old_root;
			other.root = other_root;
			other.sz = other_sz;
			throw;
		}
	}
};

}

#endif
