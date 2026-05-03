#include "Tree.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
  TreeNode *root = nullptr;
  int choice;
  string filename;

  do {
    showMenu();
    choice = getValidatedInt("Ваш вибір: ");

    switch (choice) {
    case 1:
      addNode(root, inputNote());
      break;
    case 2: {
      string ln;
      cout << "Введіть прізвище для видалення: ";
      cin >> ln;
      root = deleteNode(root, ln);
      break;
    }
    case 3:
      if (!root)
        cout << "Дерево порожнє.\n";
      else
        printTreeInOrder(root);
      break;
    case 4:
      balanceTree(root);
      cout << "Дерево збалансовано.\n";
      break;
    case 5: {
      int m = getValidatedInt("Введіть номер місяця (1-12): ");
      bool found = false;
      findByMonth(root, m, found);
      if (!found)
        cout << "Записів не знайдено.\n";
      break;
    }
    case 6: {
      cout << "Введіть ім'я файлу: ";
      cin >> filename;
      ofstream out(filename);
      if (out) {
        saveToFile(root, out);
        out.close();
        cout << "Дані збережено.\n";
      } else
        cout << "Помилка відкриття файлу!\n";
      break;
    }
    case 7:
      cout << "Введіть ім'я файлу: ";
      cin >> filename;
      loadFromFile(root, filename);
      cout << "Дані завантажено.\n";
      break;
    case 0:
      clearTree(root);
      cout << "Вихід...\n";
      break;
    default:
      cout << "Невірний пункт!\n";
    }
  } while (choice != 0);

  return 0;
}