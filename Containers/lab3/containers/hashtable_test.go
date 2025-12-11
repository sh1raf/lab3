// containers/hashtable_test.go
package containers

import (
	"testing"
	"fmt"
	"strings"
)

func TestHashTableBasicOperations(t *testing.T) {
	ht := NewHashTable(10)
	
	// Test initial state
	if !ht.IsEmpty() {
		t.Error("HashTable should be empty initially")
	}
	if ht.Size() != 0 {
		t.Errorf("Expected size 0, got %d", ht.Size())
	}
	
	// Test Insert
	ht.Insert("key1", "value1")
	ht.Insert("key2", "value2")
	ht.Insert("key3", "value3")
	
	if ht.Size() != 3 {
		t.Errorf("Expected size 3, got %d", ht.Size())
	}
	if ht.IsEmpty() {
		t.Error("HashTable should not be empty")
	}
	
	// Test Get
	val, found := ht.Get("key1")
	if !found {
		t.Error("Expected to find 'key1'")
	}
	if val != "value1" {
		t.Errorf("Expected 'value1', got '%s'", val)
	}
	
	// Test Contains
	if !ht.Contains("key2") {
		t.Error("HashTable should contain 'key2'")
	}
	if ht.Contains("nonexistent") {
		t.Error("HashTable should not contain 'nonexistent'")
	}
	
	// Test Remove
	removed := ht.Remove("key2")
	if !removed {
		t.Error("Expected to remove 'key2'")
	}
	if ht.Contains("key2") {
		t.Error("HashTable should not contain 'key2' after removal")
	}
	if ht.Size() != 2 {
		t.Errorf("Expected size 2, got %d", ht.Size())
	}
	
	// Test Keys and Values
	keys := ht.Keys()
	if len(keys) != 2 {
		t.Errorf("Expected 2 keys, got %d", len(keys))
	}
	
	values := ht.Values()
	if len(values) != 2 {
		t.Errorf("Expected 2 values, got %d", len(values))
	}
	
	// Test Clear
	ht.Clear()
	if !ht.IsEmpty() {
		t.Error("HashTable should be empty after clear")
	}
}

func TestHashTableCollisions(t *testing.T) {
	// Создаем маленькую таблицу для гарантированных коллизий
	ht := NewHashTable(3)
	
	// Вставляем несколько элементов, которые могут попасть в один bucket
	ht.Insert("a", "value1")
	ht.Insert("d", "value2") // Может быть коллизия
	ht.Insert("g", "value3") // Может быть коллизия
	
	if ht.Size() != 3 {
		t.Errorf("Expected size 3, got %d", ht.Size())
	}
	
	// Проверяем, что все значения доступны
	if !ht.Contains("a") {
		t.Error("Should contain 'a'")
	}
	if !ht.Contains("d") {
		t.Error("Should contain 'd'")
	}
	if !ht.Contains("g") {
		t.Error("Should contain 'g'")
	}
	
	// Удаляем элемент из цепочки
	ht.Remove("d")
	if ht.Contains("d") {
		t.Error("Should not contain 'd' after removal")
	}
	if ht.Size() != 2 {
		t.Errorf("Expected size 2, got %d", ht.Size())
	}
}

func TestHashTableUpdateValue(t *testing.T) {
	ht := NewHashTable(10)
	
	// Вставляем значение
	ht.Insert("key1", "value1")
	
	// Обновляем значение
	ht.Insert("key1", "updated")
	
	val, found := ht.Get("key1")
	if !found {
		t.Error("Should still contain 'key1'")
	}
	if val != "updated" {
		t.Errorf("Expected 'updated', got '%s'", val)
	}
	if ht.Size() != 1 {
		t.Errorf("Size should still be 1, got %d", ht.Size())
	}
}

func TestHashTableSerialization(t *testing.T) {
    ht := NewHashTable(10)
    
    ht.Insert("key1", "value1")
    ht.Insert("key2", "value2")
    ht.Insert("key3", "value3")
    
    data, err := ht.Serialize()
    if err != nil {
        t.Fatalf("Serialize failed: %v", err)
    }
    
    newHT := NewHashTable(1) // Different capacity
    err = newHT.Deserialize(data)
    if err != nil {
        t.Fatalf("Deserialize failed: %v", err)
    }
    
    if newHT.Size() != ht.Size() {
        t.Errorf("Expected size %d, got %d", ht.Size(), newHT.Size())
    }
    
    val, found := newHT.Get("key1")
    if !found || val != "value1" {
        t.Error("Deserialized table should contain key1=value1")
    }
}

func TestHashTableEmptyOperations(t *testing.T) {
    ht := NewHashTable(10)
    
    // Test operations on empty table
    if !ht.IsEmpty() {
        t.Error("New hash table should be empty")
    }
    
    keys := ht.Keys()
    if len(keys) != 0 {
        t.Errorf("Empty table should have 0 keys, got %d", len(keys))
    }
    
    values := ht.Values()
    if len(values) != 0 {
        t.Errorf("Empty table should have 0 values, got %d", len(values))
    }
    
    // Test removing from empty table
    if ht.Remove("nonexistent") {
        t.Error("Remove should return false for nonexistent key")
    }
}

func TestHashTableStringRepresentation(t *testing.T) {
    ht := NewHashTable(2) // Small capacity to force collisions
    
    ht.Insert("a", "1")
    ht.Insert("b", "2")
    
    str := ht.String()
    // Just verify it returns something non-empty
    if len(str) == 0 {
        t.Error("String representation should not be empty")
    }
    
    // Test with more elements
    for i := 0; i < 20; i++ {
        ht.Insert(fmt.Sprintf("key%d", i), fmt.Sprintf("value%d", i))
    }
    
    str = ht.String()
    if !strings.Contains(str, "HashTable") {
        t.Error("String representation should contain 'HashTable'")
    }
}

func TestHashTableLargeDataset(t *testing.T) {
    ht := NewHashTable(100)
    
    // Insert many elements
    for i := 0; i < 1000; i++ {
        key := fmt.Sprintf("key%d", i)
        value := fmt.Sprintf("value%d", i)
        ht.Insert(key, value)
    }
    
    if ht.Size() != 1000 {
        t.Errorf("Expected size 1000, got %d", ht.Size())
    }
    
    // Verify random samples
    for i := 0; i < 100; i++ {
        key := fmt.Sprintf("key%d", i*7)
        expected := fmt.Sprintf("value%d", i*7)
        val, found := ht.Get(key)
        if !found || val != expected {
            t.Errorf("Expected %s=%s, got %s", key, expected, val)
        }
    }
    
    // Remove half
    for i := 0; i < 500; i++ {
        key := fmt.Sprintf("key%d", i)
        if !ht.Remove(key) {
            t.Errorf("Failed to remove %s", key)
        }
    }
    
    if ht.Size() != 500 {
        t.Errorf("Expected size 500 after removal, got %d", ht.Size())
    }
}

func BenchmarkHashTableInsert(b *testing.B) {
    ht := NewHashTable(100)
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        ht.Insert(fmt.Sprintf("key%d", i), fmt.Sprintf("value%d", i))
    }
}

func BenchmarkHashTableGet(b *testing.B) {
    ht := NewHashTable(100)
    for i := 0; i < 1000; i++ {
        ht.Insert(fmt.Sprintf("key%d", i), fmt.Sprintf("value%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        ht.Get("key500")
    }
}

func BenchmarkHashTableRemove(b *testing.B) {
    // Prepare hashtable
    ht := NewHashTable(100)
    for i := 0; i < b.N+1000; i++ {
        ht.Insert(fmt.Sprintf("key%d", i), fmt.Sprintf("value%d", i))
    }
    
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        ht.Remove(fmt.Sprintf("key%d", i))
    }
}

func BenchmarkHashTableCollisionHandling(b *testing.B) {
    // Small table to force collisions
    ht := NewHashTable(5)
    b.ResetTimer()
    for i := 0; i < b.N; i++ {
        ht.Insert(fmt.Sprintf("key%d", i), fmt.Sprintf("value%d", i))
        ht.Get(fmt.Sprintf("key%d", i/2))
    }
}