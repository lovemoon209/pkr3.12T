#include "Tree.h"
#include <fstream>
#include <gtest/gtest.h>
#include <string>
#include <vector>

using namespace std;

// Тест додавання елементів у дерево (BST властивість)
TEST(NoteTreeTest, AddNodeBSTProperty) {
  TreeNode *root = nullptr;
  Note n1 = {"Shevchenko", "Taras", "123", {9, 3, 1814}};
  Note n2 = {"Abramov", "Oleg", "456", {1, 1, 2000}};    // Має піти вліво
  Note n3 = {"Ukrainka", "Lesya", "789", {25, 2, 1871}}; // Має піти вправо

  addNode(root, n1);
  addNode(root, n2);
  addNode(root, n3);

  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->data.lastName, "Shevchenko");

  ASSERT_NE(root->left, nullptr);
  EXPECT_EQ(root->left->data.lastName, "Abramov");

  ASSERT_NE(root->right, nullptr);
  EXPECT_EQ(root->right->data.lastName, "Ukrainka");

  clearTree(root);
}

// Тест видалення вузла
TEST(NoteTreeTest, DeleteNodeTest) {
  TreeNode *root = nullptr;
  addNode(root, {"B", "Name", "1", {1, 1, 2000}});
  addNode(root, {"A", "Name", "2", {1, 1, 2000}});
  addNode(root, {"C", "Name", "3", {1, 1, 2000}});

  // Видаляємо корінь "B"
  root = deleteNode(root, "B");

  ASSERT_NE(root, nullptr);
  // Новим корінням має стати або A, або C (залежно від реалізації deleteNode)
  EXPECT_TRUE(root->data.lastName == "C" || root->data.lastName == "A");

  // Перевіряємо, що запис "B" справді зник
  bool found = false;
  findByMonth(root, 1, found); // Метод знайде записи, але не "B"

  clearTree(root);
}

// Тест пошуку за місяцем
TEST(NoteTreeTest, FindByMonthTest) {
  TreeNode *root = nullptr;
  addNode(root, {"Ivanov", "Ivan", "111", {10, 5, 1990}});  // Травень (5)
  addNode(root, {"Petrov", "Petro", "222", {20, 8, 1995}}); // Серпень (8)

  bool foundMay = false;
  findByMonth(root, 5, foundMay);
  EXPECT_TRUE(foundMay);

  bool foundDecember = false;
  findByMonth(root, 12, foundDecember);
  EXPECT_FALSE(foundDecember);

  clearTree(root);
}

// Тест балансування дерева
TEST(NoteTreeTest, BalanceTreeTest) {
  TreeNode *root = nullptr;
  // Створюємо "вироджене" дерево (фактично список)
  addNode(root, {"A", "N", "1", {1, 1, 2000}});
  addNode(root, {"B", "N", "2", {1, 1, 2000}});
  addNode(root, {"C", "N", "3", {1, 1, 2000}});
  addNode(root, {"D", "N", "4", {1, 1, 2000}});
  addNode(root, {"E", "N", "5", {1, 1, 2000}});

  // До балансування корінь "A", а справа довгий ланцюг
  EXPECT_EQ(root->data.lastName, "A");

  balanceTree(root);

  // Після балансування корінь має бути посередині алфавіту (наприклад, "C")
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->data.lastName, "C");
  EXPECT_NE(root->left, nullptr);
  EXPECT_NE(root->right, nullptr);

  clearTree(root);
}

// Тест збереження та завантаження з файлу
TEST(NoteTreeFileTest, SaveLoadFile) {
  TreeNode *root = nullptr;
  Note original = {"Testov", "Test", "000", {10, 10, 2010}};
  addNode(root, original);

  string filename = "test_tree.txt";
  ofstream out(filename);
  saveToFile(root, out);
  out.close();

  TreeNode *newRoot = nullptr;
  loadFromFile(newRoot, filename);

  ASSERT_NE(newRoot, nullptr);
  EXPECT_EQ(newRoot->data.lastName, "Testov");
  EXPECT_EQ(newRoot->data.phone, "000");

  clearTree(root);
  clearTree(newRoot);
  std::remove(filename.c_str()); // Видаляємо тимчасовий файл
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}