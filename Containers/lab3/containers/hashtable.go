// containers/hashtable.go
package containers

import (
	"encoding/json"
	"fmt"
	"hash/fnv"
	"strings"
)

// HashTableNode - узел хеш-таблицы
type HashTableNode struct {
	Key   string `json:"key"`
	Value string `json:"value"`
	Next  *HashTableNode `json:"-"`
}

// HashTable - хеш-таблица с цепочками
type HashTable struct {
	buckets []*HashTableNode
	size    int
	capacity int
}

// NewHashTable создает новую хеш-таблицу
func NewHashTable(capacity int) *HashTable {
	if capacity <= 0 {
		capacity = 16
	}
	return &HashTable{
		buckets: make([]*HashTableNode, capacity),
		size:    0,
		capacity: capacity,
	}
}

// hash вычисляет хеш ключа
func (ht *HashTable) hash(key string) int {
	h := fnv.New32a()
	h.Write([]byte(key))
	return int(h.Sum32()) % ht.capacity
}

// Insert вставляет пару ключ-значение
func (ht *HashTable) Insert(key, value string) {
	index := ht.hash(key)
	
	// Проверяем, существует ли уже ключ
	current := ht.buckets[index]
	for current != nil {
		if current.Key == key {
			current.Value = value // Обновляем значение
			return
		}
		current = current.Next
	}
	
	// Добавляем новый узел в начало цепочки
	newNode := &HashTableNode{Key: key, Value: value, Next: ht.buckets[index]}
	ht.buckets[index] = newNode
	ht.size++
}

// Get возвращает значение по ключу
func (ht *HashTable) Get(key string) (string, bool) {
	index := ht.hash(key)
	current := ht.buckets[index]
	
	for current != nil {
		if current.Key == key {
			return current.Value, true
		}
		current = current.Next
	}
	
	return "", false
}

// Remove удаляет пару ключ-значение
func (ht *HashTable) Remove(key string) bool {
	index := ht.hash(key)
	current := ht.buckets[index]
	var prev *HashTableNode
	
	for current != nil {
		if current.Key == key {
			if prev == nil {
				ht.buckets[index] = current.Next
			} else {
				prev.Next = current.Next
			}
			ht.size--
			return true
		}
		prev = current
		current = current.Next
	}
	
	return false
}

// Contains проверяет наличие ключа
func (ht *HashTable) Contains(key string) bool {
	_, found := ht.Get(key)
	return found
}

// Size возвращает количество элементов
func (ht *HashTable) Size() int {
	return ht.size
}

// IsEmpty проверяет, пуста ли таблица
func (ht *HashTable) IsEmpty() bool {
	return ht.size == 0
}

// Clear очищает таблицу
func (ht *HashTable) Clear() {
	ht.buckets = make([]*HashTableNode, ht.capacity)
	ht.size = 0
}

// Keys возвращает все ключи
func (ht *HashTable) Keys() []string {
	keys := make([]string, 0, ht.size)
	
	for _, bucket := range ht.buckets {
		current := bucket
		for current != nil {
			keys = append(keys, current.Key)
			current = current.Next
		}
	}
	
	return keys
}

// Values возвращает все значения
func (ht *HashTable) Values() []string {
	values := make([]string, 0, ht.size)
	
	for _, bucket := range ht.buckets {
		current := bucket
		for current != nil {
			values = append(values, current.Value)
			current = current.Next
		}
	}
	
	return values
}

// String возвращает строковое представление таблицы
func (ht *HashTable) String() string {
	var sb strings.Builder
	sb.WriteString("HashTable {\n")
	
	for i, bucket := range ht.buckets {
		if bucket != nil {
			sb.WriteString(fmt.Sprintf("  [%d]: ", i))
			current := bucket
			for current != nil {
				sb.WriteString(fmt.Sprintf("%s:%s", current.Key, current.Value))
				if current.Next != nil {
					sb.WriteString(" -> ")
				}
				current = current.Next
			}
			sb.WriteString("\n")
		}
	}
	
	sb.WriteString("}")
	return sb.String()
}

// Serialize сериализует хеш-таблицу в JSON
func (ht *HashTable) Serialize() ([]byte, error) {
	type Entry struct {
		Key   string `json:"key"`
		Value string `json:"value"`
	}
	
	var entries []Entry
	
	for _, bucket := range ht.buckets {
		current := bucket
		for current != nil {
			entries = append(entries, Entry{Key: current.Key, Value: current.Value})
			current = current.Next
		}
	}
	
	data := map[string]interface{}{
		"entries":  entries,
		"size":     ht.size,
		"capacity": ht.capacity,
	}
	
	return json.Marshal(data)
}

// Deserialize десериализует хеш-таблицу из JSON
func (ht *HashTable) Deserialize(data []byte) error {
	type Entry struct {
		Key   string `json:"key"`
		Value string `json:"value"`
	}
	
	var container struct {
		Entries  []Entry `json:"entries"`
		Size     int     `json:"size"`
		Capacity int     `json:"capacity"`
	}
	
	if err := json.Unmarshal(data, &container); err != nil {
		return err
	}
	
	ht.capacity = container.Capacity
	ht.buckets = make([]*HashTableNode, ht.capacity)
	ht.size = 0
	
	for _, entry := range container.Entries {
		ht.Insert(entry.Key, entry.Value)
	}
	
	return nil
}

// SerializeToFile сериализует хеш-таблицу в JSON и сохраняет в файл
func (ht *HashTable) SerializeToFile(filename string) error {
    data, err := ht.Serialize()
    if err != nil {
        return fmt.Errorf("serialization failed: %w", err)
    }
    
    err = ioutil.WriteFile(filename, data, 0644)
    if err != nil {
        return fmt.Errorf("write file failed: %w", err)
    }
    
    return nil
}

// DeserializeFromFile читает файл и десериализует данные
func (ht *HashTable) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := ht.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет хеш-таблицу в бинарный файл
func (ht *HashTable) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Записываем capacity (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(ht.capacity))
    if err != nil {
        return fmt.Errorf("write capacity failed: %w", err)
    }
    
    // Записываем size (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(ht.size))
    if err != nil {
        return fmt.Errorf("write size failed: %w", err)
    }
    
    // Записываем все пары ключ-значение
    for _, bucket := range ht.buckets {
        current := bucket
        for current != nil {
            // Длина ключа
            keyLen := uint32(len(current.Key))
            err = binary.Write(writer, binary.LittleEndian, keyLen)
            if err != nil {
                return fmt.Errorf("write key length failed: %w", err)
            }
            
            // Ключ
            _, err = writer.WriteString(current.Key)
            if err != nil {
                return fmt.Errorf("write key failed: %w", err)
            }
            
            // Длина значения
            valLen := uint32(len(current.Value))
            err = binary.Write(writer, binary.LittleEndian, valLen)
            if err != nil {
                return fmt.Errorf("write value length failed: %w", err)
            }
            
            // Значение
            _, err = writer.WriteString(current.Value)
            if err != nil {
                return fmt.Errorf("write value failed: %w", err)
            }
            
            current = current.Next
        }
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает хеш-таблицу из бинарного файла
func (ht *HashTable) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем capacity
    var capacity uint32
    err = binary.Read(reader, binary.LittleEndian, &capacity)
    if err != nil {
        return fmt.Errorf("read capacity failed: %w", err)
    }
    
    // Читаем size
    var size uint32
    err = binary.Read(reader, binary.LittleEndian, &size)
    if err != nil {
        return fmt.Errorf("read size failed: %w", err)
    }
    
    // Создаем новую хеш-таблицу
    ht.capacity = int(capacity)
    ht.buckets = make([]*HashTableNode, ht.capacity)
    ht.size = 0
    
    // Читаем пары ключ-значение
    for i := uint32(0); i < size; i++ {
        // Читаем ключ
        var keyLen uint32
        err = binary.Read(reader, binary.LittleEndian, &keyLen)
        if err != nil {
            return fmt.Errorf("read key length failed: %w", err)
        }
        
        keyBytes := make([]byte, keyLen)
        _, err = io.ReadFull(reader, keyBytes)
        if err != nil {
            return fmt.Errorf("read key failed: %w", err)
        }
        
        // Читаем значение
        var valLen uint32
        err = binary.Read(reader, binary.LittleEndian, &valLen)
        if err != nil {
            return fmt.Errorf("read value length failed: %w", err)
        }
        
        valBytes := make([]byte, valLen)
        _, err = io.ReadFull(reader, valBytes)
        if err != nil {
            return fmt.Errorf("read value failed: %w", err)
        }
        
        // Вставляем в хеш-таблицу
        ht.Insert(string(keyBytes), string(valBytes))
    }
    
    return nil
}