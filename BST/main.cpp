#include <cassert>
#include <initializer_list>
#include <iostream>
#include <memory>
#include <vector>

class BinarySearchTree {
    struct Node {
        explicit Node(int value) : key(value) {}

        int key;
        // unique_ptr düyünlərin yaddaşını avtomatik azad edir.
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

    std::unique_ptr<Node> root;

    static void collectInOrder(const Node* node, std::vector<int>& keys) {
        if (!node) return;
        // Sol alt ağac, kök, sağ alt ağac sırası açarları artan qaydada verir.
        collectInOrder(node->left.get(), keys);
        keys.push_back(node->key);
        collectInOrder(node->right.get(), keys);
    }

public:
    bool insert(int key) {
        auto* link = &root;
        while (*link) {
            // Hər açarı bir dəfə saxlayırıq.
            if (key == (*link)->key) return false;
            if (key < (*link)->key) {
                link = &(*link)->left;
            } else {
                link = &(*link)->right;
            }
        }
        *link = std::make_unique<Node>(key);
        return true;
    }

    bool contains(int key) const {
        const Node* node = root.get();
        // Əlavəetmə və axtarış O(h)-dir, burada h ağacın hündürlüyüdür.
        // Ağac balanslaşdırılmır. Sıralanmış girişdə h xətti arta bilər.
        while (node) {
            if (key == node->key) return true;
            node = key < node->key ? node->left.get() : node->right.get();
        }
        return false;
    }

    std::vector<int> orderedKeys() const {
        std::vector<int> keys;
        collectInOrder(root.get(), keys);
        return keys;
    }
};

int main() {
    BinarySearchTree tree;
    assert(!tree.contains(8));
    assert(tree.orderedKeys().empty());

    for (int value : {8, 3, 10, 0, -2, 6}) tree.insert(value);
    const bool duplicateAdded = tree.insert(3);
    assert(!duplicateAdded);
    assert(tree.contains(8));
    assert(tree.contains(-2));
    assert(!tree.contains(4));

    const auto ordered = tree.orderedKeys();
    assert((ordered == std::vector<int>{-2, 0, 3, 6, 8, 10}));
    for (int key : ordered) std::cout << key << ' ';
    std::cout << '\n';
}
