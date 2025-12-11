// containers/stack_test.go
package containers

import (
	"testing"
	"fmt"
)

func TestStackBasicOperations(t *testing.T) {
	stack := NewStack()
	
	// Test initial state
	if !stack.IsEmpty() {
		t.Error("Stack should be empty initially")
	}
	if stack.Size() != 0 {
		t.Errorf("Expected size 0, got %d", stack.Size())
	}
	
	// Test Push
	stack.Push("A")
	if stack.IsEmpty() {
		t.Error("Stack should not be empty after push")
	}
	if stack.Size() != 1 {
		t.Errorf("Expected size 1, got %d", stack.Size())
	}
	
	stack.Push("B")
	stack.Push("C")
	
	// Test Peek
	val, err := stack.Peek()
	if err != nil {
		t.Errorf("Peek failed: %v", err)
	}
	if val != "C" {
		t.Errorf("Expected 'C', got '%s'", val)
	}
	
	// Test Pop
	val, err = stack.Pop()
	if err != nil {
		t.Errorf("Pop failed: %v", err)
	}
	if val != "C" {
		t.Errorf("Expected 'C', got '%s'", val)
	}
	if stack.Size() != 2 {
		t.Errorf("Expected size 2, got %d", stack.Size())
	}
	
	// Test Clear
	stack.Clear()
	if !stack.IsEmpty() {
		t.Error("Stack should be empty after clear")
	}
	if stack.Size() != 0 {
		t.Errorf("Expected size 0, got %d", stack.Size())
	}
}

func TestStackEdgeCases(t *testing.T) {
	stack := NewStack()
	
	// Test Pop on empty stack
	_, err := stack.Pop()
	if err == nil {
		t.Error("Expected error when popping from empty stack")
	}
	
	// Test Peek on empty stack
	_, err = stack.Peek()
	if err == nil {
		t.Error("Expected error when peeking empty stack")
	}
	
	// Test single element
	stack.Push("A")
	val, err := stack.Pop()
	if err != nil {
		t.Errorf("Pop failed: %v", err)
	}
	if val != "A" {
		t.Errorf("Expected 'A', got '%s'", val)
	}
	if !stack.IsEmpty() {
		t.Error("Stack should be empty after popping single element")
	}
}

func TestStackLIFOProperty(t *testing.T) {
	stack := NewStack()
	
	// Push elements
	elements := []string{"First", "Second", "Third"}
	for _, elem := range elements {
		stack.Push(elem)
	}
	
	// Pop and verify LIFO order (reverse)
	for i := len(elements) - 1; i >= 0; i-- {
		val, err := stack.Pop()
		if err != nil {
			t.Errorf("Pop failed: %v", err)
		}
		if val != elements[i] {
			t.Errorf("Expected '%s', got '%s'", elements[i], val)
		}
	}
	
	if !stack.IsEmpty() {
		t.Error("Stack should be empty after popping all elements")
	}
}

func TestStackSerialization(t *testing.T) {
    stack := NewStack()
    
    // Test empty stack serialization
    data, err := stack.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newStack := NewStack()
    err = newStack.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if !newStack.IsEmpty() {
        t.Error("Deserialized stack should be empty")
    }
    
    // Test with data
    stack.Push("A")
    stack.Push("B")
    stack.Push("C")
    
    data, err = stack.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newStack = NewStack()
    err = newStack.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if newStack.Size() != stack.Size() {
        t.Errorf("Expected size %d, got %d", stack.Size(), newStack.Size())
    }
    
    val, _ := newStack.Pop()
    if val != "C" {
        t.Errorf("Expected 'C', got '%s'", val)
    }
}

func TestStackStringRepresentation(t *testing.T) {
    stack := NewStack()
    
    // Test empty stack
    if stack.String() != "[]" {
        t.Errorf("Expected '[]', got '%s'", stack.String())
    }
    
    // Test with elements
    stack.Push("First")
    stack.Push("Second")
    
    str := stack.String()
    expected := "[Second -> First]"
    if str != expected {
        t.Errorf("Expected '%s', got '%s'", expected, str)
    }
}

func TestStackMultipleOperations(t *testing.T) {
    stack := NewStack()
    
    // Push many elements
    for i := 0; i < 1000; i++ {
        stack.Push(fmt.Sprintf("Element%d", i))
    }
    
    if stack.Size() != 1000 {
        t.Errorf("Expected size 1000, got %d", stack.Size())
    }
    
    // Pop all elements
    for i := 999; i >= 0; i-- {
        val, err := stack.Pop()
        if err != nil {
            t.Fatalf("Pop failed: %v", err)
        }
        expected := fmt.Sprintf("Element%d", i)
        if val != expected {
            t.Errorf("Expected '%s', got '%s'", expected, val)
        }
    }
    
    if !stack.IsEmpty() {
        t.Error("Stack should be empty after popping all elements")
    }
}

func BenchmarkStackPush(b *testing.B) {
    stack := NewStack()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        stack.Push(fmt.Sprintf("item%d", i))
    }
}

func BenchmarkStackPop(b *testing.B) {
    stack := NewStack()
    for i := 0; i < b.N; i++ {
        stack.Push(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        stack.Pop()
    }
}

func BenchmarkStackPeek(b *testing.B) {
    stack := NewStack()
    stack.Push("test")
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        stack.Peek()
    }
}

func BenchmarkStackPushPopSequence(b *testing.B) {
    stack := NewStack()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        stack.Push(fmt.Sprintf("item%d", i))
        if i%10 == 0 {
            stack.Pop()
        }
    }
}