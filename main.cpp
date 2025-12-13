#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <algorithm>

using namespace std;


// ==================================================================
// 1) TIMER SIMPLE
// ==================================================================
class Timer {
    chrono::high_resolution_clock::time_point startT, endT;
public:
    void start() { startT = chrono::high_resolution_clock::now(); }
    void stop()  { endT = chrono::high_resolution_clock::now(); }

    string elapsed(const string& msg) {
        double ms = chrono::duration<double, milli>(endT - startT).count();
        char buffer[100];
        sprintf(buffer, "%.4f", ms);
        return msg + string(buffer) + " ms\n";
    }
};


// ==================================================================
// 2) RED-BLACK TREE
// ==================================================================
enum Color { RED, BLACK };

struct RBNode {
    char value;
    Color color;
    RBNode *parent;
    RBNode *left;
    RBNode *right;

    RBNode(char val) : value(val), color(RED), parent(nullptr), left(nullptr), right(nullptr) {}
};

class RedBlackTree {
private:
    RBNode *root;
    RBNode *TNULL;

    void leftRotate(RBNode *x) {
        RBNode *y = x->right;
        x->right = y->left;
        if (y->left != TNULL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(RBNode *x) {
        RBNode *y = x->left;
        x->left = y->right;
        if (y->right != TNULL) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void fixInsert(RBNode *k) {
        RBNode *u;
        while (k->parent->color == RED) {
            if (k->parent == k->parent->parent->right) {
                u = k->parent->parent->left;
                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(k);
                    }
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    leftRotate(k->parent->parent);
                }
            } else {
                u = k->parent->parent->right;
                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->right) {
                        k = k->parent;
                        leftRotate(k);
                    }
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    rightRotate(k->parent->parent);
                }
            }
            if (k == root) break;
        }
        root->color = BLACK;
    }

    RBNode *searchTreeHelper(RBNode *node, char key) {
        if (node == TNULL || key == node->value) return node;
        if (key < node->value) return searchTreeHelper(node->left, key);
        return searchTreeHelper(node->right, key);
    }

    RBNode* minimum(RBNode* node) {
        while (node->left != TNULL) node = node->left;
        return node;
    }

    void rbTransplant(RBNode* u, RBNode* v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    void fixDelete(RBNode *x) {
        RBNode *w;
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void deleteNodeHelper(RBNode* z) {
        RBNode* y = z;
        RBNode* x;
        Color yOriginalColor = y->color;

        if (z->left == TNULL) {
            x = z->right;
            rbTransplant(z, z->right);
        } else if (z->right == TNULL) {
            x = z->left;
            rbTransplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                rbTransplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            rbTransplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (yOriginalColor == BLACK) fixDelete(x);
    }

public:
    RedBlackTree() {
        TNULL = new RBNode('\0');
        TNULL->color = BLACK;
        TNULL->left = TNULL;
        TNULL->right = TNULL;
        root = TNULL;
    }

    ~RedBlackTree() {
        delete TNULL;
    }

    void insert(char key) {
        RBNode *node = new RBNode(key);
        node->left = TNULL;
        node->right = TNULL;

        RBNode *y = nullptr;
        RBNode *x = this->root;

        while (x != TNULL) {
            y = x;
            if (node->value < x->value) x = x->left;
            else x = x->right;
        }

        node->parent = y;
        if (y == nullptr) root = node;
        else if (node->value < y->value) y->left = node;
        else y->right = node;

        if (node->parent == nullptr) {
            node->color = BLACK;
            return;
        }
        if (node->parent->parent == nullptr) return;

        fixInsert(node);
    }

    bool search(char k) {
        return searchTreeHelper(this->root, k) != TNULL;
    }

    bool remove(char k) {
        RBNode *z = searchTreeHelper(this->root, k);
        if (z == TNULL) return false;
        deleteNodeHelper(z);
        return true;
    }
};


// ==================================================================
// 3) ARBRE AVL
// ==================================================================
template<typename T>
class AVLTree {
private:
    struct Node {
        char key;
        T value;
        Node* left;
        Node* right;
        int hauteur;
        Node(char k, T v) : key(k), value(v), left(nullptr), right(nullptr), hauteur(1) {}
    };

    Node* root = nullptr;

    int hauteur(Node* node) {
        return node ? node->hauteur : 0;
    }

    int facteurEquilibre(Node* node) {
        return node ? hauteur(node->left) - hauteur(node->right) : 0;
    }

    void updateHauteur(Node* node) {
        if (node)
            node->hauteur = 1 + max(hauteur(node->left), hauteur(node->right));
    }

    // Rotation droite (LL)
    Node* rotationDroite(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHauteur(y);
        updateHauteur(x);
        return x;
    }

    // Rotation gauche (RR)
    Node* rotationGauche(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHauteur(x);
        updateHauteur(y);
        return y;
    }

    // Équilibrage
    Node* equilibrer(Node* node) {
        if (!node) return nullptr;
        updateHauteur(node);
        int bf = facteurEquilibre(node);

        // Cas LL
        if (bf > 1 && facteurEquilibre(node->left) >= 0)
            return rotationDroite(node);

        // Cas LR
        if (bf > 1 && facteurEquilibre(node->left) < 0) {
            node->left = rotationGauche(node->left);
            return rotationDroite(node);
        }

        // Cas RR
        if (bf < -1 && facteurEquilibre(node->right) <= 0)
            return rotationGauche(node);

        // Cas RL
        if (bf < -1 && facteurEquilibre(node->right) > 0) {
            node->right = rotationDroite(node->right);
            return rotationGauche(node);
        }

        return node;
    }

    Node* insert(Node* node, char key, T value) {
        if (!node) return new Node(key, value);

        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else {
            node->value = value;
            return node;
        }

        return equilibrer(node);
    }

    bool search(Node* node, char key) {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    Node* minNode(Node* node) {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node* remove(Node* node, char key) {
        if (!node) return nullptr;

        if (key < node->key)
            node->left = remove(node->left, key);
        else if (key > node->key)
            node->right = remove(node->right, key);
        else {
            if (!node->left || !node->right) {
                Node* temp = node->left ? node->left : node->right;
                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                Node* temp = minNode(node->right);
                node->key = temp->key;
                node->value = temp->value;
                node->right = remove(node->right, temp->key);
            }
        }

        if (!node) return nullptr;
        return equilibrer(node);
    }

public:
    void insert(char k, T v) { root = insert(root, k, v); }
    bool search(char k) { return search(root, k); }
    void removeKey(char k) { root = remove(root, k); }
};


// ==================================================================
// 4) ARBRE BINAIRE SIMPLE
// ==================================================================
template<typename T>
class BinaryTree {
private:
    struct Node {
        char key;
        T value;
        Node* left;
        Node* right;
        Node(char k, T v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    // INSERTION ITERATIVE
    void insertIterative(char key, T value) {
        if (!root) {
            root = new Node(key, value);
            return;
        }

        Node* current = root;
        Node* parent = nullptr;

        while (current) {
            parent = current;
            if (key == current->key) {
                current->value = value;
                return;
            }
            if (key < current->key)
                current = current->left;
            else
                current = current->right;
        }

        Node* newNode = new Node(key, value);
        if (key < parent->key)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    // RECHERCHE ITERATIVE
    bool findIterative(char key) {
        Node* current = root;
        while (current) {
            if (key == current->key) return true;
            if (key < current->key)
                current = current->left;
            else
                current = current->right;
        }
        return false;
    }

    Node* minValue(Node* r) {
        while (r && r->left) r = r->left;
        return r;
    }

    Node* removeNode(Node* r, char key) {
        if (!r) return nullptr;

        if (key < r->key) r->left = removeNode(r->left, key);
        else if (key > r->key) r->right = removeNode(r->right, key);
        else {
            if (!r->left)  { Node* t = r->right; delete r; return t; }
            if (!r->right) { Node* t = r->left;  delete r; return t; }

            Node* temp = minValue(r->right);
            r->key = temp->key;
            r->value = temp->value;
            r->right = removeNode(r->right, temp->key);
        }
        return r;
    }

public:
    void insert(char k, T v) { insertIterative(k, v); }
    bool search(char k)      { return findIterative(k); }
    void removeKey(char k)   { root = removeNode(root, k); }
};


// ==================================================================
//
// ==================================================================
int main(int argc, char* argv[])
{
    size_t COUNT = 100000000;
    string filename = "lettres.txt";

    if (argc > 1) filename = argv[1];
    if (argc > 2) COUNT = atoi(argv[2]);

    srand(static_cast<unsigned>(time(nullptr)));
    Timer timer;

    cout << "\n+================================================+\n";
    cout << "|   COMPARAISON DE STRUCTURES DE DONNEES        |\n";
    cout << "+================================================+\n\n";

    // Lecture du fichier
    cout << ">> Lecture du fichier : " << filename << " ...";

    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cout << "\n Impossible d'ouvrir " << filename << "\n";
        return 1;
    }

    vector<char> chars;
    chars.reserve(COUNT);

    char c;
    while (chars.size() < COUNT && inputFile.get(c)) {
        chars.push_back(c);
    }

    inputFile.close();

    if (chars.empty()) {
        cout << "\n Aucun caractere lu dans le fichier.\n";
        return 1;
    }

    size_t realCount = chars.size();
    cout << " OK\n";
    cout << ">> Nombre TOTAL de caracteres lus : " << realCount << "\n";
    cout << ">> Limite maximale (COUNT) : " << COUNT << "\n";

    if (realCount >= COUNT) {
        cout << ">> ATTENTION: Limite COUNT atteinte, fichier peut contenir plus de donnees\n";
    } else {
        cout << ">> Fin du fichier atteinte\n";
    }
    cout << "\n";

    char testChar = chars[realCount / 2];
    char delChar  = chars[realCount / 3];

    cout << ">> Caractere de test (reche) : '" << testChar << "' (code ASCII: " << (int)testChar << ")\n";
    cout << ">> Caractere de test (supp) : '" << delChar << "' (code ASCII: " << (int)delChar << ")\n\n";


    // TEST 1 : RED-BLACK TREE
    cout << "+--------------------------------------------------+\n";
    cout << "| TEST 1 : Red-Black Tree                          |\n";
    cout << "+--------------------------------------------------+\n";

    RedBlackTree rbt;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (char ch : chars) rbt.insert(ch);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    bool found1 = rbt.search(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (found1 ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    bool removed1 = rbt.remove(delChar);
    timer.stop();
    cout << "\n    Resultat : " << (removed1 ? "Supprime" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 2 : STD::SET
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 2 : std::set<char> (Red-Black Tree STL)    |\n";
    cout << "+--------------------------------------------------+\n";

    set<char> stlSet;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (char ch : chars) stlSet.insert(ch);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    auto it2 = stlSet.find(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (it2 != stlSet.end() ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    size_t erased2 = stlSet.erase(delChar);
    timer.stop();
    cout << "\n    Resultat : " << (erased2 > 0 ? "Supprime" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 3 : UNORDERED_SET
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 3 : std::unordered_set<char> (Hash Table)  |\n";
    cout << "+--------------------------------------------------+\n";

    unordered_set<char> uSet;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (char ch : chars) uSet.insert(ch);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    auto it3 = uSet.find(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (it3 != uSet.end() ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    size_t erased3 = uSet.erase(delChar);
    timer.stop();
    cout << "\n    Resultat : " << (erased3 > 0 ? "Supprime" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 4 : STD::MAP
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 4 : std::map<char, int>   |\n";
    cout << "+--------------------------------------------------+\n";

    map<char, int> stlMap;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        stlMap[chars[i]] = i;
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    auto it4 = stlMap.find(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (it4 != stlMap.end() ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    size_t erased4 = stlMap.erase(delChar);
    timer.stop();
    cout << "\n    Resultat : " << (erased4 > 0 ? "Supprime" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 5 : UNORDERED_MAP
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 5 : std::unordered_map<char, int>          |\n";
    cout << "+--------------------------------------------------+\n";

    unordered_map<char, int> uMap;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        uMap[chars[i]] = i;
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    auto it5 = uMap.find(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (it5 != uMap.end() ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    size_t erased5 = uMap.erase(delChar);
    timer.stop();
    cout << "\n    Resultat : " << (erased5 > 0 ? "Supprime" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 6 : ARBRE AVL (NOUVEAU!)
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 6 : AVL Tree                                 |\n";
    cout << "+--------------------------------------------------+\n";

    AVLTree<int> avl;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        avl.insert(chars[i], i);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    bool found6 = avl.search(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (found6 ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    avl.removeKey(delChar);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");


    // TEST 7 : BST SIMPLE
    cout << "\n\n+--------------------------------------------------+\n";
    cout << "| TEST 7 : Arbre Binaire Simple                     |\n";
    cout << "+--------------------------------------------------+\n";

    BinaryTree<int> bt;

    cout << "  > Insertion de " << realCount << " caracteres...";
    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        bt.insert(chars[i], i);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Recherche du caractere '" << testChar << "'...";
    timer.start();
    bool found7 = bt.search(testChar);
    timer.stop();
    cout << "\n    Resultat : " << (found7 ? "Trouve" : "Non trouve");
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n  > Suppression du caractere '" << delChar << "'...";
    timer.start();
    bt.removeKey(delChar);
    timer.stop();
    cout << "\n    " << timer.elapsed("Temps : ");

    cout << "\n+================================================+\n";
    cout << "|             BENCHMARK TERMINE                  |\n";
    cout << "+================================================+\n\n";

    return 0;
}
