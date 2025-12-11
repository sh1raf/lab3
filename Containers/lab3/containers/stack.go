package containers

import (
	"bufio"
    "encoding/binary"
    "io"
    "io/ioutil"
    "os"
)

type StackNode struct {
	data string
	next *StackNode
}

type Stack struct {
	top  *StackNode
	size int
}

func NewStack() *Stack {
	return &Stack{
		top:  nil,
		size: 0,
	}
}

func (s *Stack) Push(value string) {
	newNode := &StackNode{data: value, next: s.top}
	s.top = newNode
	s.size++
}

func (s *Stack) Pop() (string, error) {
	if s.top == nil {
		return "", fmt.Errorf("stack is empty")
	}
	
	value := s.top.data
	s.top = s.top.next
	s.size--
	return value, nil
}

func (s *Stack) Peek() (string, error) {
	if s.top == nil {
		return "", fmt.Errorf("stack is empty")
	}
	return s.top.data, nil
}

func (s *Stack) Size() int {
	return s.size
}

func (s *Stack) IsEmpty() bool {
	return s.size == 0
}

func (s *Stack) Clear() {
	s.top = nil
	s.size = 0
}

func (s *Stack) String() string {
	if s.top == nil {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	
	current := s.top
	for current != nil {
		sb.WriteString(current.data)
		if current.next != nil {
			sb.WriteString(" -> ")
		}
		current = current.next
	}
	sb.WriteString("]")
	return sb.String()
}

func (s *Stack) Serialize() ([]byte, error) {
	type StackNodeData struct {
		Data string `json:"data"`
	}
	
	var nodes []StackNodeData
	current := s.top
	for current != nil {
		nodes = append(nodes, StackNodeData{Data: current.data})
		current = current.next
	}
	
	for i, j := 0, len(nodes)-1; i < j; i, j = i+1, j-1 {
		nodes[i], nodes[j] = nodes[j], nodes[i]
	}
	
	data := map[string]interface{}{
		"nodes": nodes,
		"size":  s.size,
	}
	
	return json.Marshal(data)
}

func (s *Stack) Deserialize(data []byte) error {
	type StackNodeData struct {
		Data string `json:"data"`
	}
	
	var container struct {
		Nodes []StackNodeData `json:"nodes"`
		Size  int             `json:"size"`
	}
	
	if err := json.Unmarshal(data, &container); err != nil {
		return err
	}
	
	s.Clear()
	for _, node := range container.Nodes {
		s.Push(node.Data)
	}
	
	return nil
}

// SerializeToFile сериализует стек в JSON и сохраняет в файл
func (s *Stack) SerializeToFile(filename string) error {
    data, err := s.Serialize()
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
func (s *Stack) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := s.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет стек в бинарный файл
func (s *Stack) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Записываем размер стека (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(s.size))
    if err != nil {
        return fmt.Errorf("write size failed: %w", err)
    }
    
    // Собираем элементы стека в слайс (снизу вверх)
    elements := make([]string, 0, s.size)
    current := s.top
    for current != nil {
        elements = append(elements, current.data)
        current = current.next
    }
    
    // Записываем элементы в обратном порядке (чтобы при загрузке правильно восстановить)
    for i := len(elements) - 1; i >= 0; i-- {
        // Длина строки (4 байта)
        strLen := uint32(len(elements[i]))
        err = binary.Write(writer, binary.LittleEndian, strLen)
        if err != nil {
            return fmt.Errorf("write string length failed: %w", err)
        }
        
        // Сама строка
        _, err = writer.WriteString(elements[i])
        if err != nil {
            return fmt.Errorf("write string failed: %w", err)
        }
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает стек из бинарного файла
func (s *Stack) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем размер стека
    var size uint32
    err = binary.Read(reader, binary.LittleEndian, &size)
    if err != nil {
        return fmt.Errorf("read size failed: %w", err)
    }
    
    // Очищаем текущий стек
    s.Clear()
    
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
        
        // Добавляем в стек (используем временный стек для правильного порядка)
        s.Push(string(buffer))
    }
    
    return nil
}