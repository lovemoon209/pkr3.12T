#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>

struct Date {
  int day;
  int month;
  int year;
};

struct Note {
  std::string lastName;
  std::string firstName;
  std::string phone;
  Date birthday;
};

struct TreeNode {
  Note data;
  TreeNode *left;
  TreeNode *right;
};

// Прототипи функцій
void showMenu();
int getValidatedInt(std::string message);
Note inputNote();

void addNode(TreeNode *&root, Note data);
TreeNode *deleteNode(TreeNode *root, std::string lastName);
void printTreeInOrder(TreeNode *root);
void findByMonth(TreeNode *root, int month, bool &found);

void saveToFile(TreeNode *root, std::ostream &out);
void loadFromFile(TreeNode *&root, std::string filename);
void clearTree(TreeNode *&root);

// Балансування (через проміжний вектор)
void treeToVector(TreeNode *root, std::vector<Note> &nodes);
TreeNode *buildBalancedTree(const std::vector<Note> &nodes, int start, int end);
void balanceTree(TreeNode *&root);

#endif