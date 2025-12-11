package containers

import (
	"errors"
	"fmt"
)

// Color представляет цвет узла
type Color bool

const (
	RED   Color = false
	BLACK Color = true
)

// RBTreeNode узел красно-черного дерева
type RBTreeNode struct {
	data   int
	color  Color
	left   *RBTreeNode
	right  *RBTreeNode
	parent *RBTreeNode
}

// RBTree красно-черное дерево
type RBTree struct {
	root *RBTreeNode
	nil  *RBTreeNode // sentinel node
}

// CreateRBTree создает новое красно-черное дерево
func CreateRBTree() *RBTree {
	nilNode := &RBTreeNode{
		color:  BLACK,
		left:   nil,
		right:  nil,
		parent: nil,
	}
	// Замыкаем ссылки на себя
	nilNode.left = nilNode
	nilNode.right = nilNode
	nilNode.parent = nilNode

	return &RBTree{
		nil:  nilNode,
		root: nilNode,
	}
}

// DestroyRBTree уничтожает дерево и освобождает память
func DestroyRBTree(tree *RBTree) {
	destroyRBTreeHelper(tree, tree.root)
	tree = nil
}

func destroyRBTreeHelper(tree *RBTree, node *RBTreeNode) {
	if node != tree.nil {
		destroyRBTreeHelper(tree, node.left)
		destroyRBTreeHelper(tree, node.right)
		node = nil
	}
}

// LeftRotate выполняет левый поворот
func LeftRotate(tree *RBTree, x *RBTreeNode) {
	y := x.right
	x.right = y.left

	if y.left != tree.nil {
		y.left.parent = x
	}

	y.parent = x.parent

	if x.parent == tree.nil {
		tree.root = y
	} else if x == x.parent.left {
		x.parent.left = y
	} else {
		x.parent.right = y
	}

	y.left = x
	x.parent = y
}

// RightRotate выполняет правый поворот
func RightRotate(tree *RBTree, y *RBTreeNode) {
	x := y.left
	y.left = x.right

	if x.right != tree.nil {
		x.right.parent = y
	}

	x.parent = y.parent

	if y.parent == tree.nil {
		tree.root = x
	} else if y == y.parent.left {
		y.parent.left = x
	} else {
		y.parent.right = x
	}

	x.right = y
	y.parent = x
}

// InsertFixup восстанавливает свойства красно-черного дерева после вставки
func InsertFixup(tree *RBTree, z *RBTreeNode) {
	for z.parent.color == RED {
		if z.parent == z.parent.parent.left {
			y := z.parent.parent.right
			if y.color == RED {
				z.parent.color = BLACK
				y.color = BLACK
				z.parent.parent.color = RED
				z = z.parent.parent
			} else {
				if z == z.parent.right {
					z = z.parent
					LeftRotate(tree, z)
				}
				z.parent.color = BLACK
				z.parent.parent.color = RED
				RightRotate(tree, z.parent.parent)
			}
		} else {
			y := z.parent.parent.left
			if y.color == RED {
				z.parent.color = BLACK
				y.color = BLACK
				z.parent.parent.color = RED
				z = z.parent.parent
			} else {
				if z == z.parent.left {
					z = z.parent
					RightRotate(tree, z)
				}
				z.parent.color = BLACK
				z.parent.parent.color = RED
				LeftRotate(tree, z.parent.parent)
			}
		}
	}
	tree.root.color = BLACK
}

// InsertRBTree вставляет новый узел в дерево
func InsertRBTree(tree *RBTree, val int) {
	z := &RBTreeNode{
		data:   val,
		color:  RED,
		left:   tree.nil,
		right:  tree.nil,
		parent: tree.nil,
	}

	y := tree.nil
	x := tree.root

	for x != tree.nil {
		y = x
		if z.data < x.data {
			x = x.left
		} else {
			x = x.right
		}
	}

	z.parent = y

	if y == tree.nil {
		tree.root = z
	} else if z.data < y.data {
		y.left = z
	} else {
		y.right = z
	}

	InsertFixup(tree, z)
}

// DeleteFixup восстанавливает свойства красно-черного дерева после удаления
func DeleteFixup(tree *RBTree, x *RBTreeNode) {
	for x != tree.root && x.color == BLACK {
		if x == x.parent.left {
			w := x.parent.right
			if w.color == RED {
				w.color = BLACK
				x.parent.color = RED
				LeftRotate(tree, x.parent)
				w = x.parent.right
			}
			if w.left.color == BLACK && w.right.color == BLACK {
				w.color = RED
				x = x.parent
			} else {
				if w.right.color == BLACK {
					w.left.color = BLACK
					w.color = RED
					RightRotate(tree, w)
					w = x.parent.right
				}
				w.color = x.parent.color
				x.parent.color = BLACK
				w.right.color = BLACK
				LeftRotate(tree, x.parent)
				x = tree.root
			}
		} else {
			w := x.parent.left
			if w.color == RED {
				w.color = BLACK
				x.parent.color = RED
				RightRotate(tree, x.parent)
				w = x.parent.left
			}

			if w.right.color == BLACK && w.left.color == BLACK {
				w.color = RED
				x = x.parent
			} else {
				if w.left.color == BLACK {
					w.right.color = BLACK
					w.color = RED
					LeftRotate(tree, w)
					w = x.parent.left
				}
				w.color = x.parent.color
				x.parent.color = BLACK
				w.left.color = BLACK
				RightRotate(tree, x.parent)
				x = tree.root
			}
		}
	}
	x.color = BLACK
}

// FindSuccessor находит преемника узла
func FindSuccessor(tree *RBTree, node *RBTreeNode) *RBTreeNode {
	current := node.right
	for current.left != tree.nil {
		current = current.left
	}
	return current
}

// Transplant заменяет одно поддерево другим
func Transplant(tree *RBTree, u, v *RBTreeNode) {
	if u.parent == tree.nil {
		tree.root = v
	} else if u == u.parent.left {
		u.parent.left = v
	} else {
		u.parent.right = v
	}
	v.parent = u.parent
}

// DeleteRBTree удаляет узел из дерева
func DeleteRBTree(tree *RBTree, val int) error {
	z := FindRBTree(tree, val)
	if z == tree.nil {
		return errors.New("node not found")
	}

	y := z
	var x *RBTreeNode
	yOriginalColor := y.color

	// Случай 1: У узла нет левого потомка
	if z.left == tree.nil {
		x = z.right
		Transplant(tree, z, z.right)
	} else if z.right == tree.nil {
		// Случай 2: У узла нет правого потомка
		x = z.left
		Transplant(tree, z, z.left)
	} else {
		// Случай 3: У узла есть оба потомка
		y = FindSuccessor(tree, z)
		yOriginalColor = y.color
		x = y.left

		if y.parent == z {
			x.parent = y
		} else {
			Transplant(tree, y, y.left)
			y.left = z.left
			y.left.parent = y
		}

		Transplant(tree, z, y)
		y.right = z.right
		y.right.parent = y
		y.color = z.color
	}

	if yOriginalColor == BLACK {
		DeleteFixup(tree, x)
	}

	return nil
}

// FindRBTree ищет узел с заданным значением
func FindRBTree(tree *RBTree, val int) *RBTreeNode {
	current := tree.root
	for current != tree.nil && current.data != val {
		if val < current.data {
			current = current.left
		} else {
			current = current.right
		}
	}
	return current
}

// PrintTreeNode вспомогательная функция для печати дерева
func PrintTreeNode(root *RBTreeNode, isLeft bool, prefix string, tree *RBTree) {
	if root == tree.nil {
		return
	}

	if root.right != tree.nil {
		newPrefix := prefix
		if isLeft {
			newPrefix += "│   "
		} else {
			newPrefix += "    "
		}
		PrintTreeNode(root.right, false, newPrefix, tree)
	}

	fmt.Print(prefix)
	if isLeft {
		fmt.Print("└── ")
	} else {
		fmt.Print("┌── ")
	}

	colorStr := "B"
	if root.color == RED {
		colorStr = "R"
	}
	fmt.Printf("%d[%s]\n", root.data, colorStr)

	if root.left != tree.nil {
		newPrefix := prefix
		if isLeft {
			newPrefix += "    "
		} else {
			newPrefix += "│   "
		}
		PrintTreeNode(root.left, true, newPrefix, tree)
	}
}

// PrintTree печатает все дерево
func PrintTree(tree *RBTree, prefix string) {
	if tree.root == tree.nil {
		return
	}

	root := tree.root

	if root.right != tree.nil {
		PrintTreeNode(root.right, false, prefix+"    ", tree)
	}

	fmt.Print(prefix)
	fmt.Print("┌── ")
	colorStr := "B"
	if root.color == RED {
		colorStr = "R"
	}
	fmt.Printf("%d[%s]\n", root.data, colorStr)

	if root.left != tree.nil {
		PrintTreeNode(root.left, true, prefix+"    ", tree)
	}
}