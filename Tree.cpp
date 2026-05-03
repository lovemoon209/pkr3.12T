#include "Tree.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

void showMenu() {
  cout << "\n--- МЕНЮ (Бінарне дерево) ---\n";
  cout << "1. Додати запис\n";
  cout << "2. Видалити запис (за прізвищем)\n";
  cout << "3. Переглянути всі записи (алфавітний порядок)\n";
  cout << "4. Балансувати дерево\n";
  cout << "5. Пошук за місяцем народження\n";
  cout << "6. Зберегти у файл\n";
  cout << "7. Завантажити з файлу\n";
  cout << "0. Вихід\n";
}

int getValidatedInt(string message) {
  int value;
  while (true) {
    cout << message;
    if (cin >> value)
      return value;
    cout << "Помилка! Введіть ціле число.\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}

Note inputNote() {
  Note n;
  cout << "Прізвище: ";
  cin >> n.lastName;
  cout << "Ім'я: ";
  cin >> n.firstName;
  cout << "Телефон: ";
  cin >> n.phone;
  n.birthday.day = getValidatedInt("День народження: ");
  n.birthday.month = getValidatedInt("Місяць народження: ");
  n.birthday.year = getValidatedInt("Рік народження: ");
  return n;
}

void addNode(TreeNode *&root, Note data) {
  if (!root) {
    root = new TreeNode{data, nullptr, nullptr};
  } else if (data.lastName < root->data.lastName) {
    addNode(root->left, data);
  } else {
    addNode(root->right, data);
  }
}

TreeNode *findMin(TreeNode *root) {
  while (root->left)
    root = root->left;
  return root;
}

TreeNode *deleteNode(TreeNode *root, string lastName) {
  if (!root)
    return nullptr;
  if (lastName < root->data.lastName) {
    root->left = deleteNode(root->left, lastName);
  } else if (lastName > root->data.lastName) {
    root->right = deleteNode(root->right, lastName);
  } else {
    if (!root->left) {
      TreeNode *temp = root->right;
      delete root;
      return temp;
    } else if (!root->right) {
      TreeNode *temp = root->left;
      delete root;
      return temp;
    }
    TreeNode *temp = findMin(root->right);
    root->data = temp->data;
    root->right = deleteNode(root->right, temp->data.lastName);
  }
  return root;
}

void printTreeInOrder(TreeNode *root) {
  if (!root)
    return;
  printTreeInOrder(root->left);
  cout << root->data.lastName << " " << root->data.firstName
       << " | Тел: " << root->data.phone
       << " | Дата: " << root->data.birthday.day << "."
       << root->data.birthday.month << "." << root->data.birthday.year << endl;
  printTreeInOrder(root->right);
}

void findByMonth(TreeNode *root, int month, bool &found) {
  if (!root)
    return;
  findByMonth(root->left, month, found);
  if (root->data.birthday.month == month) {
    cout << root->data.lastName << " " << root->data.firstName
         << " (День: " << root->data.birthday.day << ")\n";
    found = true;
  }
  findByMonth(root->right, month, found);
}

void saveToFile(TreeNode *root, ostream &out) {
  if (!root)
    return;
  // Зберігаємо у префіксному порядку для полегшення відновлення структури
  out << root->data.lastName << " " << root->data.firstName << " "
      << root->data.phone << " " << root->data.birthday.day << " "
      << root->data.birthday.month << " " << root->data.birthday.year << endl;
  saveToFile(root->left, out);
  saveToFile(root->right, out);
}

void loadFromFile(TreeNode *&root, string filename) {
  ifstream in(filename);
  if (!in) {
    cout << "Файл не знайдено!\n";
    return;
  }
  clearTree(root);
  Note n;
  while (in >> n.lastName >> n.firstName >> n.phone >> n.birthday.day >>
         n.birthday.month >> n.birthday.year) {
    addNode(root, n);
  }
  in.close();
}

void clearTree(TreeNode *&root) {
  if (!root)
    return;
  clearTree(root->left);
  clearTree(root->right);
  delete root;
  root = nullptr;
}

// Функції для балансування
void treeToVector(TreeNode *root, vector<Note> &nodes) {
  if (!root)
    return;
  treeToVector(root->left, nodes);
  nodes.push_back(root->data);
  treeToVector(root->right, nodes);
}

TreeNode *buildBalancedTree(const vector<Note> &nodes, int start, int end) {
  if (start > end)
    return nullptr;
  int mid = (start + end) / 2;
  TreeNode *node = new TreeNode{nodes[mid], nullptr, nullptr};
  node->left = buildBalancedTree(nodes, start, mid - 1);
  node->right = buildBalancedTree(nodes, mid + 1, end);
  return node;
}

void balanceTree(TreeNode *&root) {
  vector<Note> nodes;
  treeToVector(root, nodes);
  clearTree(root);
  root = buildBalancedTree(nodes, 0, nodes.size() - 1);
}