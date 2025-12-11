// containers/sllist_test.go
package containers

import (
	"testing"
	"fmt"
)

func TestSinglyLinkedListBasicOperations(t *testing.T) {
	sll := NewSLList()
	
	// Test initial state
	if !sll.IsEmpty() {
		t.Error("List should be empty initially")
	}
	if sll.Size() != 0 {
		t.Errorf("Expected size 0, got %d", sll.Size())
	}
	
	// Test AddToHead
	sll.AddToHead("A")
	if sll.Size() != 1 {
		t.Errorf("Expected size 1, got %d", sll.Size())
	}
	
	// Test AddToTail
	sll.AddToTail("B")
	if sll.Size() != 2 {
		t.Errorf("Expected size 2, got %d", sll.Size())
	}
	
	// Test AddBefore
	err := sll.AddBefore("B", "C")
	if err != nil {
		t.Errorf("AddBefore failed: %v", err)
	}
	if sll.Size() != 3 {
		t.Errorf("Expected size 3, got %d", sll.Size())
	}
	
	// Test AddAfter
	err = sll.AddAfter("A", "D")
	if err != nil {
		t.Errorf("AddAfter failed: %v", err)
	}
	if sll.Size() != 4 {
		t.Errorf("Expected size 4, got %d", sll.Size())
	}
	
	// Test RemoveHead
	err = sll.RemoveHead()
	if err != nil {
		t.Errorf("RemoveHead failed: %v", err)
	}
	if sll.Size() != 3 {
		t.Errorf("Expected size 3, got %d", sll.Size())
	}
	
	// Test RemoveTail
	err = sll.RemoveTail()
	if err != nil {
		t.Errorf("RemoveTail failed: %v", err)
	}
	if sll.Size() != 2 {
		t.Errorf("Expected size 2, got %d", sll.Size())
	}
	
	// Test RemoveByValue
	err = sll.RemoveByValue("C")
	if err != nil {
		t.Errorf("RemoveByValue failed: %v", err)
	}
	if sll.Size() != 1 {
		t.Errorf("Expected size 1, got %d", sll.Size())
	}
	
	// Test Find
	node := sll.Find("D")
	if node == nil {
		t.Error("Expected to find node with value 'D'")
	}
	
	// Test Contains
	if !sll.Contains("D") {
		t.Error("List should contain 'D'")
	}
	if sll.Contains("X") {
		t.Error("List should not contain 'X'")
	}
	
	// Test Clear
	sll.Clear()
	if !sll.IsEmpty() {
		t.Error("List should be empty after clear")
	}
}

func TestSinglyLinkedListStringRepresentation(t *testing.T) {
	sll := NewSLList()
	
	// Test empty list
	str := sll.String()
	if str != "[]" {
		t.Errorf("Expected '[]', got '%s'", str)
	}
	
	// Test with elements
	sll.AddToTail("A")
	sll.AddToTail("B")
	sll.AddToTail("C")
	
	str = sll.String()
	expected := "[A -> B -> C]"
	if str != expected {
		t.Errorf("Expected '%s', got '%s'", expected, str)
	}
}

func TestSinglyLinkedListSerialization(t *testing.T) {
    sll := NewSLList()
    
    // Test empty list
    data, err := sll.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newSLL := NewSLList()
    err = newSLL.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if !newSLL.IsEmpty() {
        t.Error("Deserialized list should be empty")
    }
    
    // Test with data
    sll.AddToTail("A")
    sll.AddToTail("B")
    sll.AddToTail("C")
    
    data, err = sll.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newSLL = NewSLList()
    err = newSLL.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if newSLL.Size() != sll.Size() {
        t.Errorf("Expected size %d, got %d", sll.Size(), newSLL.Size())
    }
    
    str := newSLL.String()
    expected := "[A -> B -> C]"
    if str != expected {
        t.Errorf("Expected '%s', got '%s'", expected, str)
    }
}

func TestSinglyLinkedListEdgeCases(t *testing.T) {
    sll := NewSLList()
    
    // Test operations on single element
    sll.AddToHead("Single")
    
    err := sll.RemoveTail()
    if err != nil {
        t.Errorf("RemoveTail failed: %v", err)
    }
    if !sll.IsEmpty() {
        t.Error("List should be empty after removing single element")
    }
    
    // Test Find on empty list
    if sll.Find("anything") != nil {
        t.Error("Find should return nil for empty list")
    }
    
    // Test AddBefore/AddAfter on empty list
    err = sll.AddBefore("nonexistent", "new")
    if err == nil {
        t.Error("AddBefore should fail on empty list")
    }
    
    err = sll.AddAfter("nonexistent", "new")
    if err == nil {
        t.Error("AddAfter should fail on empty list")
    }
}

func BenchmarkSinglyLinkedListAddToHead(b *testing.B) {
    sll := NewSLList()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        sll.AddToHead("test")
    }
}

func BenchmarkSinglyLinkedListAddToTail(b *testing.B) {
    sll := NewSLList()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        sll.AddToTail("test")
    }
}

func BenchmarkSinglyLinkedListFind(b *testing.B) {
    sll := NewSLList()
    for i := 0; i < 1000; i++ {
        sll.AddToTail(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        sll.Find("item500")
    }
}

func BenchmarkSinglyLinkedListRemoveByValue(b *testing.B) {
    sll := NewSLList()
    for i := 0; i < b.N+1000; i++ {
        sll.AddToTail(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        sll.RemoveByValue(fmt.Sprintf("item%d", i))
    }
}