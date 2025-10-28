#include <iostream>
#include <fstream>

using namespace std;

struct tree {
    int info;
    tree* left;
    tree* right;
    bool ind = true;
    tree(int x) : info(x), left(nullptr), right(nullptr), ind(false) {}
    tree() : info(0), left(nullptr), right(nullptr), ind(true) {}

    void add(int x) {
        if (ind == true) {
            ind = false;
            info = x;
        }
        else if (x > info) {
            if (right == NULL)
                right = new tree(x);
            right->add(x);
        }
        else if (x < info) {
            if (left == NULL)
                left = new tree(x);
            left->add(x);
        }
    }

    tree* deletee(int y) {
        if (y < info && left != nullptr) {
            left = left->deletee(y);
        }
        else if (y > info && right != nullptr) {
            right = right->deletee(y);
        }
        else if (y == info) {
            if (left == nullptr) {
                tree* temp = right;
                delete this;
                return temp;
            }
            else if (right == nullptr) {
                tree* temp = left;
                delete this;
                return temp;
            }
            else {
                tree* min = right;
                while (min->left != nullptr) {
                    min = min->left;
                }
                info = min->info;
                right = right->deletee(min->info);
            }
        }
        return this;
    }
    
};
tree* deleteNodee(tree* root, int value) {
    if (root == nullptr)
        return nullptr;
    return root->deletee(value);
}

void PrLeftObxod(tree* dr, ofstream& fout) {
    if (dr != nullptr) {
        fout << dr->info << endl;
        PrLeftObxod(dr->left, fout);
        PrLeftObxod(dr->right, fout);
    }
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    tree* drevo = new tree();
    int x;
    int deleteX;
    fin >> deleteX;
    while (fin >> x) {
        drevo->add(x);
    }
    drevo = deleteNodee(drevo, deleteX);
    PrLeftObxod(drevo, fout);

    fin.close();
    fout.close();
    return 0;
}