package containers

import (
    // добавьте эти импорты
    "bufio"
    "encoding/binary"
    "io"
    "io/ioutil"
    "os"
)

type DLNode struct {
	value string
	prev  *DLNode
	next  *DLNode
}

type DLList struct {
	head *DLNode
	tail *DLNode
	size int
}

func NewDLList() *DLList {
	return &DLList{
		head: nil,
		tail: nil,
		size: 0,
	}
}

func (l *DLList) AddToHead(value string) {
	newNode := &DLNode{value: value}
	
	if l.head == nil {
		l.head = newNode
		l.tail = newNode
	} else {
		newNode.next = l.head
		l.head.prev = newNode
		l.head = newNode
	}
	l.size++
}

func (l *DLList) AddToTail(value string) {
	newNode := &DLNode{value: value}
	
	if l.tail == nil {
		l.head = newNode
		l.tail = newNode
	} else {
		newNode.prev = l.tail
		l.tail.next = newNode
		l.tail = newNode
	}
	l.size++
}

func (l *DLList) AddBefore(targetValue, newValue string) error {
	current := l.head
	for current != nil && current.value != targetValue {
		current = current.next
	}
	
	if current == nil {
		return fmt.Errorf("target value not found")
	}
	
	if current == l.head {
		l.AddToHead(newValue)
		return nil
	}
	
	newNode := &DLNode{value: newValue}
	newNode.prev = current.prev
	newNode.next = current
	current.prev.next = newNode
	current.prev = newNode
	l.size++
	return nil
}

func (l *DLList) AddAfter(targetValue, newValue string) error {
	current := l.head
	for current != nil && current.value != targetValue {
		current = current.next
	}
	
	if current == nil {
		return fmt.Errorf("target value not found")
	}
	
	if current == l.tail {
		l.AddToTail(newValue)
		return nil
	}
	
	newNode := &DLNode{value: newValue}
	newNode.prev = current
	newNode.next = current.next
	current.next.prev = newNode
	current.next = newNode
	l.size++
	return nil
}

func (l *DLList) RemoveHead() error {
	if l.head == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head == l.tail {
		l.head = nil
		l.tail = nil
	} else {
		l.head = l.head.next
		if l.head != nil {
			l.head.prev = nil
		}
	}
	l.size--
	return nil
}

func (l *DLList) RemoveTail() error {
	if l.tail == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head == l.tail {
		l.head = nil
		l.tail = nil
	} else {
		l.tail = l.tail.prev
		if l.tail != nil {
			l.tail.next = nil
		}
	}
	l.size--
	return nil
}

func (l *DLList) RemoveByValue(value string) error {
	current := l.head
	for current != nil && current.value != value {
		current = current.next
	}
	
	if current == nil {
		return fmt.Errorf("value not found")
	}
	
	if current == l.head {
		return l.RemoveHead()
	}
	
	if current == l.tail {
		return l.RemoveTail()
	}
	
	current.prev.next = current.next
	current.next.prev = current.prev
	l.size--
	return nil
}

func (l *DLList) Find(value string) *DLNode {
	current := l.head
	for current != nil {
		if current.value == value {
			return current
		}
		current = current.next
	}
	return nil
}

func (l *DLList) Contains(value string) bool {
	return l.Find(value) != nil
}

func (l *DLList) Size() int {
	return l.size
}

func (l *DLList) IsEmpty() bool {
	return l.size == 0
}

func (l *DLList) Clear() {
	l.head = nil
	l.tail = nil
	l.size = 0
}

func (l *DLList) GetHead() *DLNode {
	return l.head
}

func (l *DLList) GetTail() *DLNode {
	return l.tail
}

func (l *DLList) StringForward() string {
	if l.head == nil {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	
	current := l.head
	for current != nil {
		sb.WriteString(current.value)
		if current.next != nil {
			sb.WriteString(" <-> ")
		}
		current = current.next
	}
	sb.WriteString("]")
	return sb.String()
}

func (l *DLList) StringBackward() string {
	if l.tail == nil {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	
	current := l.tail
	for current != nil {
		sb.WriteString(current.value)
		if current.prev != nil {
			sb.WriteString(" <-> ")
		}
		current = current.prev
	}
	sb.WriteString("]")
	return sb.String()
}

func (l *DLList) Serialize() ([]byte, error) {
	type ListNode struct {
		Value string `json:"value"`
	}
	
	var nodes []ListNode
	current := l.head
	for current != nil {
		nodes = append(nodes, ListNode{Value: current.value})
		current = current.next
	}
	
	data := map[string]interface{}{
		"nodes": nodes,
		"size":  l.size,
	}
	
	return json.Marshal(data)
}

func (l *DLList) Deserialize(data []byte) error {
	type ListNode struct {
		Value string `json:"value"`
	}
	
	var container struct {
		Nodes []ListNode `json:"nodes"`
		Size  int        `json:"size"`
	}
	
	if err := json.Unmarshal(data, &container); err != nil {
		return err
	}
	
	l.Clear()
	for _, node := range container.Nodes {
		l.AddToTail(node.Value)
	}
	
	return nil
}

// SerializeToFile сериализует двусвязный список в JSON и сохраняет в файл
func (l *DLList) SerializeToFile(filename string) error {
    data, err := l.Serialize()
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
func (l *DLList) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := l.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет двусвязный список в бинарный файл
func (l *DLList) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Записываем размер списка (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(l.size))
    if err != nil {
        return fmt.Errorf("write size failed: %w", err)
    }
    
    // Записываем каждый элемент
    current := l.head
    for current != nil {
        // Длина строки (4 байта)
        strLen := uint32(len(current.value))
        err = binary.Write(writer, binary.LittleEndian, strLen)
        if err != nil {
            return fmt.Errorf("write string length failed: %w", err)
        }
        
        // Сама строка
        _, err = writer.WriteString(current.value)
        if err != nil {
            return fmt.Errorf("write string failed: %w", err)
        }
        
        current = current.next
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает двусвязный список из бинарного файла
func (l *DLList) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем размер списка
    var size uint32
    err = binary.Read(reader, binary.LittleEndian, &size)
    if err != nil {
        return fmt.Errorf("read size failed: %w", err)
    }
    
    // Очищаем список
    l.Clear()
    
    // Читаем элементы
    for i := uint32(0); i < size; i++ {
        // Читаем длину строки
        var strLen uint32
        err = binary.Read(reader, binary.LittleEndian, &strLen)
        if err != nil {
            return fmt.Errorf("read string length failed: %w", err)
        }
        
        // Читаем строку
        buffer := make([]byte, strLen)
        _, err = io.ReadFull(reader, buffer)
        if err != nil {
            return fmt.Errorf("read string failed: %w", err)
        }
        
        // Добавляем в конец списка
        l.AddToTail(string(buffer))
    }
    
    return nil
}