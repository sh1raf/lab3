// containers/bst_test.go
package containers

import (
	"testing"
	"fmt"
)

func TestBinarySearchTreeBasicOperations(t *testing.T) {
	bst := NewBinarySearchTree()
	
	// Test initial state
	if !bst.IsEmpty() {
		t.Error("BST should be empty initially")
	}
	if bst.Size() != 0 {
		t.Errorf("Expected size 0, got %d", bst.Size())
	}
	
	// Test Insert
	bst.Insert("C")
	bst.Insert("A")
	bst.Insert("B")
	bst.Insert("D")
	
	if bst.Size() != 4 {
		t.Errorf("Expected size 4, got %d", bst.Size())
	}
	if bst.IsEmpty() {
		t.Error("BST should not be empty")
	}
	
	// Test Search
	if !bst.Search("A") {
		t.Error("Should find 'A'")
	}
	if !bst.Search("B") {
		t.Error("Should find 'B'")
	}
	if !bst.Search("C") {
		t.Error("Should find 'C'")
	}
	if !bst.Search("D") {
		t.Error("Should find 'D'")
	}
	if bst.Search("X") {
		t.Error("Should not find 'X'")
	}
	
	// Test traversal orders
	inOrder := bst.InOrder()
	expectedInOrder := []string{"A", "B", "C", "D"}
	if !compareSlices(inOrder, expectedInOrder) {
		t.Errorf("InOrder traversal incorrect: %v", inOrder)
	}
	
	preOrder := bst.PreOrder()
	// Порядок может отличаться в зависимости от структуры дерева
	if len(preOrder) != 4 {
		t.Errorf("Expected 4 elements in PreOrder, got %d", len(preOrder))
	}
	
	postOrder := bst.PostOrder()
	if len(postOrder) != 4 {
		t.Errorf("Expected 4 elements in PostOrder, got %d", len(postOrder))
	}
	
	// Test Remove
	if !bst.Remove("B") {
		t.Error("Should remove 'B'")
	}
	if bst.Search("B") {
		t.Error("Should not find 'B' after removal")
	}
	if bst.Size() != 3 {
		t.Errorf("Expected size 3, got %d", bst.Size())
	}
	
	// Test Height
	height := bst.Height()
	if height <= 0 {
		t.Errorf("Height should be positive, got %d", height)
	}
	
	// Test Clear
	bst.Clear()
	if !bst.IsEmpty() {
		t.Error("BST should be empty after clear")
	}
}

func TestBinarySearchTreeComplexRemovals(t *testing.T) {
	bst := NewBinarySearchTree()
	
	// Создаем более сложное дерево
	values := []string{"F", "B", "G", "A", "D", "C", "E", "H"}
	for _, v := range values {
		bst.Insert(v)
	}
	
	if bst.Size() != 8 {
		t.Errorf("Expected size 8, got %d", bst.Size())
	}
	
	// Удаляем лист
	if !bst.Remove("A") {
		t.Error("Should remove leaf 'A'")
	}
	
	// Удаляем узел с одним потомком
	bst.Remove("H") // H - лист или узел с одним потомком
	
	// Удаляем узел с двумя потомками
	if !bst.Remove("B") {
		t.Error("Should remove node with two children 'B'")
	}
	
	// Проверяем, что остальные значения доступны
	remaining := []string{"C", "D", "E", "F", "G"}
	for _, v := range remaining {
		if !bst.Search(v) {
			t.Errorf("Should still find '%s'", v)
		}
	}
	
	// Проверяем обход
	inOrder := bst.InOrder()
	// Должен быть отсортирован
	for i := 1; i < len(inOrder); i++ {
		if inOrder[i] < inOrder[i-1] {
			t.Errorf("InOrder not sorted: %v", inOrder)
			break
		}
	}
}

func compareSlices(a, b []string) bool {
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}

func TestBinarySearchTreeSerialization(t *testing.T) {
    bst := NewBinarySearchTree()
    
    bst.Insert("D")
    bst.Insert("B")
    bst.Insert("F")
    bst.Insert("A")
    bst.Insert("C")
    bst.Insert("E")
    bst.Insert("G")
    
    data, err := bst.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newBST := NewBinarySearchTree()
    err = newBST.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if newBST.Size() != bst.Size() {
        t.Errorf("Expected size %d, got %d", bst.Size(), newBST.Size())
    }
    
    // Verify structure
    if !newBST.Search("D") {
        t.Error("Deserialized tree should contain 'D'")
    }
    if !newBST.Search("A") {
        t.Error("Deserialized tree should contain 'A'")
    }
}

func TestBinarySearchTreeHeight(t *testing.T) {
    bst := NewBinarySearchTree()
    
    // Empty tree
    if bst.Height() != 0 {
        t.Errorf("Empty tree height should be 0, got %d", bst.Height())
    }
    
    // Single node
    bst.Insert("M")
    if bst.Height() != 1 {
        t.Errorf("Single node tree height should be 1, got %d", bst.Height())
    }
    
    // Balanced tree
    bst.Insert("G")
    bst.Insert("T")
    if bst.Height() != 2 {
        t.Errorf("Balanced tree height should be 2, got %d", bst.Height())
    }
    
    // Skewed tree
    bst2 := NewBinarySearchTree()
    for i := 0; i < 10; i++ {
        bst2.Insert(fmt.Sprintf("%d", i))
    }
    if bst2.Height() != 10 {
        t.Errorf("Skewed tree height should be 10, got %d", bst2.Height())
    }
}

func TestBinarySearchTreeString(t *testing.T) {
    bst := NewBinarySearchTree()
    
    // Empty tree
    if bst.String() != "Empty tree" {
        t.Errorf("Empty tree string should be 'Empty tree', got '%s'", bst.String())
    }
    
    // Non-empty tree
    bst.Insert("D")
    bst.Insert("B")
    bst.Insert("F")
    
    str := bst.String()
    if len(str) == 0 {
        t.Error("Tree string representation should not be empty")
    }
}

func TestBinarySearchTreeClearAndReuse(t *testing.T) {
    bst := NewBinarySearchTree()
    
    // Fill tree
    for i := 0; i < 100; i++ {
        bst.Insert(fmt.Sprintf("%d", i))
    }
    
    if bst.Size() != 100 {
        t.Errorf("Expected size 100, got %d", bst.Size())
    }
    
    // Clear
    bst.Clear()
    if !bst.IsEmpty() {
        t.Error("Tree should be empty after clear")
    }
    
    // Reuse
    bst.Insert("NewRoot")
    bst.Insert("LeftChild")
    bst.Insert("RightChild")
    
    if bst.Size() != 3 {
        t.Errorf("Expected size 3 after reuse, got %d", bst.Size())
    }
}

func TestBinarySearchTreeDuplicateValues(t *testing.T) {
    bst := NewBinarySearchTree()
    
    // Insert duplicates (BST should ignore or handle them)
    bst.Insert("A")
    bst.Insert("A") // Duplicate
    bst.Insert("A") // Duplicate
    
    // BST typically doesn't allow duplicates, so size should be 1
    if bst.Size() > 1 {
        t.Errorf("BST should not insert duplicates, size should be 1, got %d", bst.Size())
    }
}

func BenchmarkBSTInsert(b *testing.B) {
    bst := NewBinarySearchTree()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        bst.Insert(fmt.Sprintf("%d", i))
    }
}

func BenchmarkBSTSearch(b *testing.B) {
    bst := NewBinarySearchTree()
    for i := 0; i < 10000; i++ {
        bst.Insert(fmt.Sprintf("%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        bst.Search("5000")
    }
}

func BenchmarkBSTRemove(b *testing.B) {
    // Prepare tree
    bst := NewBinarySearchTree()
    for i := 0; i < b.N+10000; i++ {
        bst.Insert(fmt.Sprintf("%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        bst.Remove(fmt.Sprintf("%d", i))
    }
}

func BenchmarkBSTInOrderTraversal(b *testing.B) {
    bst := NewBinarySearchTree()
    for i := 0; i < 1000; i++ {
        bst.Insert(fmt.Sprintf("%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        bst.InOrder()
    }
}