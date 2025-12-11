package containers

import (
	"fmt"
	"testing"
)

func TestArrayAppendAndSize(t *testing.T) {
	arr := NewArray(2)
	
	if arr.Size() != 0 {
		t.Errorf("Expected size 0, got %d", arr.Size())
	}
	if !arr.IsEmpty() {
		t.Error("Expected array to be empty")
	}
	
	arr.Append("A")
	arr.Append("B")
	
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
	if arr.IsEmpty() {
		t.Error("Expected array not to be empty")
	}
}

func TestArrayGetAt(t *testing.T) {
	arr := NewArray(3)
	arr.Append("A")
	arr.Append("B")
	arr.Append("C")
	
	val, err := arr.GetAt(1)
	if err != nil {
		t.Errorf("GetAt failed: %v", err)
	}
	if val != "B" {
		t.Errorf("Expected 'B', got '%s'", val)
	}
	
	_, err = arr.GetAt(5)
	if err == nil {
		t.Error("Expected error for out of bounds access")
	}
}

func TestArrayInsertAt(t *testing.T) {
	arr := NewArray(3)
	arr.Append("A")
	arr.Append("C")
	
	err := arr.InsertAt(1, "B")
	if err != nil {
		t.Errorf("InsertAt failed: %v", err)
	}
	
	if arr.Size() != 3 {
		t.Errorf("Expected size 3, got %d", arr.Size())
	}
	
	val, _ := arr.GetAt(1)
	if val != "B" {
		t.Errorf("Expected 'B', got '%s'", val)
	}
}

func TestArrayRemoveAt(t *testing.T) {
	arr := NewArray(3)
	arr.Append("A")
	arr.Append("B")
	arr.Append("C")
	
	err := arr.RemoveAt(1)
	if err != nil {
		t.Errorf("RemoveAt failed: %v", err)
	}
	
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
	
	val, _ := arr.GetAt(1)
	if val != "C" {
		t.Errorf("Expected 'C', got '%s'", val)
	}
}

func TestArrayFindAndContains(t *testing.T) {
	arr := NewArray(3)
	arr.Append("A")
	arr.Append("B")
	arr.Append("C")
	
	index, found := arr.Find("B")
	if !found {
		t.Error("Expected to find 'B'")
	}
	if index != 1 {
		t.Errorf("Expected index 1, got %d", index)
	}
	
	if !arr.Contains("B") {
		t.Error("Expected array to contain 'B'")
	}
	if arr.Contains("X") {
		t.Error("Expected array not to contain 'X'")
	}
}

func TestArrayString(t *testing.T) {
	arr := NewArray(3)
	if arr.String() != "[]" {
		t.Errorf("Expected '[]', got '%s'", arr.String())
	}
	
	arr.Append("A")
	arr.Append("B")
	
	if arr.String() != "[A, B]" {
		t.Errorf("Expected '[A, B]', got '%s'", arr.String())
	}
}

func TestArrayClear(t *testing.T) {
	arr := NewArray(3)
	arr.Append("A")
	arr.Append("B")
	arr.Append("C")
	
	arr.Clear()
	
	if arr.Size() != 0 {
		t.Errorf("Expected size 0 after clear, got %d", arr.Size())
	}
	if !arr.IsEmpty() {
		t.Error("Expected array to be empty after clear")
	}
}

func TestArraySerialization(t *testing.T) {
	arr := NewArray(3)
	arr.Append("One")
	arr.Append("Two")
	arr.Append("Three")
	
	data, err := arr.Serialize()
	if err != nil {
		t.Fatalf("Serialize failed: %v", err)
	}
	
	newArr := NewArray(1)
	err = newArr.Deserialize(data)
	if err != nil {
		t.Fatalf("Deserialize failed: %v", err)
	}
	
	if newArr.Size() != arr.Size() {
		t.Errorf("Expected size %d, got %d", arr.Size(), newArr.Size())
	}
	
	for i := 0; i < arr.Size(); i++ {
		val1, _ := arr.GetAt(i)
		val2, _ := newArr.GetAt(i)
		if val1 != val2 {
			t.Errorf("Mismatch at index %d: %s != %s", i, val1, val2)
		}
	}
}

func TestArrayCapacity(t *testing.T) {
    arr := NewArray(5)
    
    if arr.Capacity() != 5 {
        t.Errorf("Expected capacity 5, got %d", arr.Capacity())
    }
    
    // Test resizing
    for i := 0; i < 10; i++ {
        arr.Append(fmt.Sprintf("Item%d", i))
    }
    
    if arr.Capacity() < 10 {
        t.Errorf("Expected capacity >= 10 after resizing, got %d", arr.Capacity())
    }
}

func TestArraySetAt(t *testing.T) {
    arr := NewArray(3)
    arr.Append("A")
    arr.Append("B")
    arr.Append("C")
    
    // Test valid set
    err := arr.SetAt(1, "X")
    if err != nil {
        t.Errorf("SetAt failed: %v", err)
    }
    
    val, _ := arr.GetAt(1)
    if val != "X" {
        t.Errorf("Expected 'X', got '%s'", val)
    }
    
    // Test invalid set
    err = arr.SetAt(5, "Y")
    if err == nil {
        t.Error("Expected error for out of bounds SetAt")
    }
}

func TestArrayEdgeCases(t *testing.T) {
    arr := NewArray(0) // Should default to capacity 10
    if arr.Capacity() <= 0 {
        t.Error("Array should have positive capacity")
    }
    
    // Test multiple insertions and deletions
    for i := 0; i < 100; i++ {
        arr.Append(fmt.Sprintf("%d", i))
    }
    
    for i := 99; i >= 0; i-- {
        err := arr.RemoveAt(i)
        if err != nil {
            t.Errorf("RemoveAt failed at index %d: %v", i, err)
        }
    }
    
    if !arr.IsEmpty() {
        t.Error("Array should be empty after removing all elements")
    }
}

func BenchmarkArrayAppend(b *testing.B) {
    arr := NewArray(10)
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        arr.Append(fmt.Sprintf("item%d", i))
    }
}

func BenchmarkArrayInsertAtBeginning(b *testing.B) {
    arr := NewArray(b.N + 10)
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        arr.InsertAt(0, fmt.Sprintf("item%d", i))
    }
}

func BenchmarkArrayFind(b *testing.B) {
    arr := NewArray(b.N + 10)
    for i := 0; i < 1000; i++ {
        arr.Append(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        arr.Find("item500")
    }
}

func BenchmarkArrayRemoveAt(b *testing.B) {
    // Prepare array with many elements
    arr := NewArray(b.N + 1000)
    for i := 0; i < b.N+1000; i++ {
        arr.Append(fmt.Sprintf("item%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        arr.RemoveAt(0) // Remove from beginning (worst case)
    }
}