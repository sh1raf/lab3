// containers/queue_test.go
package containers

import (
	"testing"
	"fmt"
)

func TestQueueBasicOperations(t *testing.T) {
	queue := NewQueue()
	
	// Test initial state
	if !queue.IsEmpty() {
		t.Error("Queue should be empty initially")
	}
	if queue.Size() != 0 {
		t.Errorf("Expected size 0, got %d", queue.Size())
	}
	
	// Test Enqueue
	queue.Enqueue("A")
	if queue.IsEmpty() {
		t.Error("Queue should not be empty after enqueue")
	}
	if queue.Size() != 1 {
		t.Errorf("Expected size 1, got %d", queue.Size())
	}
	
	queue.Enqueue("B")
	queue.Enqueue("C")
	
	// Test Peek
	val, err := queue.Peek()
	if err != nil {
		t.Errorf("Peek failed: %v", err)
	}
	if val != "A" {
		t.Errorf("Expected 'A', got '%s'", val)
	}
	
	// Test Dequeue
	val, err = queue.Dequeue()
	if err != nil {
		t.Errorf("Dequeue failed: %v", err)
	}
	if val != "A" {
		t.Errorf("Expected 'A', got '%s'", val)
	}
	if queue.Size() != 2 {
		t.Errorf("Expected size 2, got %d", queue.Size())
	}
	
	// Test Clear
	queue.Clear()
	if !queue.IsEmpty() {
		t.Error("Queue should be empty after clear")
	}
	if queue.Size() != 0 {
		t.Errorf("Expected size 0, got %d", queue.Size())
	}
}

func TestQueueFIFOProperty(t *testing.T) {
	queue := NewQueue()
	
	// Enqueue elements
	elements := []string{"First", "Second", "Third", "Fourth", "Fifth"}
	for _, elem := range elements {
		queue.Enqueue(elem)
	}
	
	// Dequeue and verify FIFO order
	for _, expected := range elements {
		val, err := queue.Dequeue()
		if err != nil {
			t.Errorf("Dequeue failed: %v", err)
		}
		if val != expected {
			t.Errorf("Expected '%s', got '%s'", expected, val)
		}
	}
	
	if !queue.IsEmpty() {
		t.Error("Queue should be empty after dequeuing all elements")
	}
}

func TestQueueSerialization(t *testing.T) {
    queue := NewQueue()
    
    // Test empty queue
    data, err := queue.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newQueue := NewQueue()
    err = newQueue.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if !newQueue.IsEmpty() {
        t.Error("Deserialized queue should be empty")
    }
    
    // Test with data
    queue.Enqueue("A")
    queue.Enqueue("B")
    queue.Enqueue("C")
    
    data, err = queue.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newQueue = NewQueue()
    err = newQueue.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if newQueue.Size() != queue.Size() {
        t.Errorf("Expected size %d, got %d", queue.Size(), newQueue.Size())
    }
    
    val, _ := newQueue.Dequeue()
    if val != "A" {
        t.Errorf("Expected 'A', got '%s'", val)
    }
}

func TestQueueStringRepresentation(t *testing.T) {
    queue := NewQueue()
    
    // Test empty queue
    if queue.String() != "[]" {
        t.Errorf("Expected '[]', got '%s'", queue.String())
    }
    
    // Test with elements
    queue.Enqueue("First")
    queue.Enqueue("Second")
    queue.Enqueue("Third")
    
    str := queue.String()
    expected := "[First -> Second -> Third]"
    if str != expected {
        t.Errorf("Expected '%s', got '%s'", expected, str)
    }
}

func TestQueueMixedOperations(t *testing.T) {
    queue := NewQueue()
    
    // Enqueue and dequeue mixed
    queue.Enqueue("A")
    queue.Enqueue("B")
    
    val, err := queue.Dequeue()
    if err != nil {
        t.Fatalf("Dequeue failed: %v", err)
    }
    if val != "A" {
        t.Errorf("Expected 'A', got '%s'", val)
    }
    
    queue.Enqueue("C")
    queue.Enqueue("D")
    
    // Peek multiple times
    peek1, _ := queue.Peek()
    peek2, _ := queue.Peek()
    if peek1 != peek2 || peek1 != "B" {
        t.Errorf("Peek should return consistent result: got %s and %s", peek1, peek2)
    }
    
    // Clear and verify
    queue.Clear()
    if !queue.IsEmpty() {
        t.Error("Queue should be empty after clear")
    }
}

func BenchmarkQueueEnqueue(b *testing.B) {
    queue := NewQueue()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        queue.Enqueue(fmt.Sprintf("item%d", i))
    }
}

func BenchmarkQueueDequeue(b *testing.B) {
    queue := NewQueue()
    for i := 0; i < b.N; i++ {
        queue.Enqueue(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        queue.Dequeue()
    }
}

func BenchmarkQueueEnqueueDequeueMixed(b *testing.B) {
    queue := NewQueue()
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        queue.Enqueue(fmt.Sprintf("item%d", i))
        if i%3 == 0 {
            queue.Dequeue()
        }
    }
}

func BenchmarkQueuePeek(b *testing.B) {
    queue := NewQueue()
    queue.Enqueue("test")
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        queue.Peek()
    }
}