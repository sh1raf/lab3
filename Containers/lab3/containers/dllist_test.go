// containers/dllist_test.go
package containers

import (
	"testing"
	"fmt"
)

func TestDoublyLinkedListBasicOperations(t *testing.T) {
	dll := NewDLList()
	
	// Test initial state
	if !dll.IsEmpty() {
		t.Error("List should be empty initially")
	}
	if dll.Size() != 0 {
		t.Errorf("Expected size 0, got %d", dll.Size())
	}
	
	// Test AddToHead
	dll.AddToHead("A")
	if dll.Size() != 1 {
		t.Errorf("Expected size 1, got %d", dll.Size())
	}
	if dll.IsEmpty() {
		t.Error("List should not be empty")
	}
	
	// Test AddToTail
	dll.AddToTail("B")
	if dll.Size() != 2 {
		t.Errorf("Expected size 2, got %d", dll.Size())
	}
	
	// Test AddBefore
	err := dll.AddBefore("B", "C")
	if err != nil {
		t.Errorf("AddBefore failed: %v", err)
	}
	if dll.Size() != 3 {
		t.Errorf("Expected size 3, got %d", dll.Size())
	}
	
	// Test AddAfter
	err = dll.AddAfter("A", "D")
	if err != nil {
		t.Errorf("AddAfter failed: %v", err)
	}
	if dll.Size() != 4 {
		t.Errorf("Expected size 4, got %d", dll.Size())
	}
	
	// Test RemoveByValue
	err = dll.RemoveByValue("C")
	if err != nil {
		t.Errorf("RemoveByValue failed: %v", err)
	}
	if dll.Size() != 3 {
		t.Errorf("Expected size 3, got %d", dll.Size())
	}
	
	// Test RemoveHead
	err = dll.RemoveHead()
	if err != nil {
		t.Errorf("RemoveHead failed: %v", err)
	}
	if dll.Size() != 2 {
		t.Errorf("Expected size 2, got %d", dll.Size())
	}
	
	// Test RemoveTail
	err = dll.RemoveTail()
	if err != nil {
		t.Errorf("RemoveTail failed: %v", err)
	}
	if dll.Size() != 1 {
		t.Errorf("Expected size 1, got %d", dll.Size())
	}
	
	// Test Find
	node := dll.Find("D")
	if node == nil {
		t.Error("Expected to find node with value 'D'")
	}
	
	// Test Contains
	if !dll.Contains("D") {
		t.Error("List should contain 'D'")
	}
	if dll.Contains("X") {
		t.Error("List should not contain 'X'")
	}
	
	// Test Clear
	dll.Clear()
	if !dll.IsEmpty() {
		t.Error("List should be empty after clear")
	}
}

func TestDoublyLinkedListEdgeCases(t *testing.T) {
	dll := NewDLList()
	
	// Test operations on empty list
	err := dll.RemoveHead()
	if err == nil {
		t.Error("Expected error when removing from empty list")
	}
	
	err = dll.RemoveTail()
	if err == nil {
		t.Error("Expected error when removing from empty list")
	}
	
	err = dll.RemoveByValue("nonexistent")
	if err == nil {
		t.Error("Expected error when removing nonexistent value")
	}
	
	// Test single element
	dll.AddToHead("A")
	if dll.Size() != 1 {
		t.Errorf("Expected size 1, got %d", dll.Size())
	}
	
	err = dll.RemoveByValue("A")
	if err != nil {
		t.Errorf("Failed to remove single element: %v", err)
	}
	if !dll.IsEmpty() {
		t.Error("List should be empty")
	}
}

func TestDoublyLinkedListStringRepresentation(t *testing.T) {
	dll := NewDLList()
	
	// Test empty list
	forward := dll.StringForward()
	backward := dll.StringBackward()
	
	if forward != "[]" {
		t.Errorf("Expected '[]', got '%s'", forward)
	}
	if backward != "[]" {
		t.Errorf("Expected '[]', got '%s'", backward)
	}
	
	// Test with elements
	dll.AddToTail("A")
	dll.AddToTail("B")
	dll.AddToTail("C")
	
	forward = dll.StringForward()
	expectedForward := "[A <-> B <-> C]"
	if forward != expectedForward {
		t.Errorf("Expected '%s', got '%s'", expectedForward, forward)
	}
	
	backward = dll.StringBackward()
	expectedBackward := "[C <-> B <-> A]"
	if backward != expectedBackward {
		t.Errorf("Expected '%s', got '%s'", expectedBackward, backward)
	}
}

func TestDoublyLinkedListSerialization(t *testing.T) {
	dll := NewDLList()
	dll.AddToTail("A")
	dll.AddToTail("B")
	dll.AddToTail("C")
	
	// Serialize
	data, err := dll.Serialize()
	if err != nil {
		t.Fatalf("Serialize failed: %v", err)
	}
	
	// Deserialize into new list
	newDLL := NewDLList()
	err = newDLL.Deserialize(data)
	if err != nil {
		t.Fatalf("Deserialize failed: %v", err)
	}
	
	// Compare
	if newDLL.Size() != dll.Size() {
		t.Errorf("Expected size %d, got %d", dll.Size(), newDLL.Size())
	}
	
	// Compare forward traversal
	curr1 := dll.GetHead()
	curr2 := newDLL.GetHead()
	
	for curr1 != nil && curr2 != nil {
		if curr1.value != curr2.value {
			t.Errorf("value mismatch: %s != %s", curr1.value, curr2.value)
		}
		curr1 = curr1.next
		curr2 = curr2.next
	}
	
	if curr1 != nil || curr2 != nil {
		t.Error("Lists have different lengths after deserialization")
	}
}

func BenchmarkDoublyLinkedListAddToTail(b *testing.B) {
	dll := NewDLList()
	for i := 0; i < b.N; i++ {
		dll.AddToTail("test")
	}
}

func TestDoublyLinkedListReverseTraversal(t *testing.T) {
    dll := NewDLList()
    
    // Test empty list
    backward := dll.StringBackward()
    if backward != "[]" {
        t.Errorf("Expected '[]', got '%s'", backward)
    }
    
    // Test with elements
    dll.AddToHead("C")
    dll.AddToHead("B")
    dll.AddToHead("A")
    
    backward = dll.StringBackward()
    expected := "[C <-> B <-> A]"
    if backward != expected {
        t.Errorf("Expected '%s', got '%s'", expected, backward)
    }
}

func TestDoublyLinkedListGetMethods(t *testing.T) {
    dll := NewDLList()
    
    // Test empty list
    if dll.GetHead() != nil {
        t.Error("GetHead should return nil for empty list")
    }
    if dll.GetTail() != nil {
        t.Error("GetTail should return nil for empty list")
    }
    
    // Test with elements
    dll.AddToTail("A")
    dll.AddToTail("B")
    
    head := dll.GetHead()
    tail := dll.GetTail()
    
    if head == nil || head.value != "A" {
        t.Error("GetHead should return first element")
    }
    if tail == nil || tail.value != "B" {
        t.Error("GetTail should return last element")
    }
}

func TestDoublyLinkedListStressTest(t *testing.T) {
    dll := NewDLList()
    
    // Add many elements
    for i := 0; i < 10000; i++ {
        dll.AddToTail(fmt.Sprintf("Element%d", i))
    }
    
    if dll.Size() != 10000 {
        t.Errorf("Expected size 10000, got %d", dll.Size())
    }
    
    // Remove half from head
    for i := 0; i < 5000; i++ {
        err := dll.RemoveHead()
        if err != nil {
            t.Fatalf("RemoveHead failed at iteration %d: %v", i, err)
        }
    }
    
    if dll.Size() != 5000 {
        t.Errorf("Expected size 5000 after removals, got %d", dll.Size())
    }
    
    // Clear
    dll.Clear()
    if !dll.IsEmpty() {
        t.Error("List should be empty after clear")
    }
}

func BenchmarkDoublyLinkedListAddToHead(b *testing.B) {
    dll := NewDLList()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        dll.AddToHead("test")
    }
}

func BenchmarkDoublyLinkedListFind(b *testing.B) {
    dll := NewDLList()
    for i := 0; i < 1000; i++ {
        dll.AddToTail(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        dll.Find("item500")
    }
}

func BenchmarkDoublyLinkedListSerialization(b *testing.B) {
    dll := NewDLList()
    for i := 0; i < 100; i++ {
        dll.AddToTail(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        dll.Serialize()
    }
}