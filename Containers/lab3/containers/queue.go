package containers

import (
    "bufio"
    "encoding/binary"
    "io"
    "io/ioutil"
    "os"
)
type QueueNode struct {
	data string
	next *QueueNode
}

type Queue struct {
	front *QueueNode
	rear  *QueueNode
	size  int
}

func NewQueue() *Queue {
	return &Queue{
		front: nil,
		rear:  nil,
		size:  0,
	}
}

func (q *Queue) Enqueue(value string) {
	newNode := &QueueNode{data: value}
	
	if q.rear == nil {
		q.front = newNode
		q.rear = newNode
	} else {
		q.rear.next = newNode
		q.rear = newNode
	}
	q.size++
}

func (q *Queue) Dequeue() (string, error) {
	if q.front == nil {
		return "", fmt.Errorf("queue is empty")
	}
	
	value := q.front.data
	q.front = q.front.next
	
	if q.front == nil {
		q.rear = nil
	}
	
	q.size--
	return value, nil
}

func (q *Queue) Peek() (string, error) {
	if q.front == nil {
		return "", fmt.Errorf("queue is empty")
	}
	return q.front.data, nil
}

func (q *Queue) Size() int {
	return q.size
}

func (q *Queue) IsEmpty() bool {
	return q.size == 0
}

func (q *Queue) Clear() {
	q.front = nil
	q.rear = nil
	q.size = 0
}

func (q *Queue) String() string {
	if q.front == nil {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	
	current := q.front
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

func (q *Queue) Serialize() ([]byte, error) {
	type QueueNodeData struct {
		Data string `json:"data"`
	}
	
	var nodes []QueueNodeData
	current := q.front
	for current != nil {
		nodes = append(nodes, QueueNodeData{Data: current.data})
		current = current.next
	}
	
	data := map[string]interface{}{
		"nodes": nodes,
		"size":  q.size,
	}
	
	return json.Marshal(data)
}

func (q *Queue) Deserialize(data []byte) error {
	type QueueNodeData struct {
		Data string `json:"data"`
	}
	
	var container struct {
		Nodes []QueueNodeData `json:"nodes"`
		Size  int             `json:"size"`
	}
	
	if err := json.Unmarshal(data, &container); err != nil {
		return err
	}
	
	q.Clear()
	for _, node := range container.Nodes {
		q.Enqueue(node.Data)
	}
	
	return nil
}

// SerializeToFile сериализует очередь в JSON и сохраняет в файл
func (q *Queue) SerializeToFile(filename string) error {
    data, err := q.Serialize()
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
func (q *Queue) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := q.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет очередь в бинарный файл
func (q *Queue) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Записываем размер очереди (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(q.size))
    if err != nil {
        return fmt.Errorf("write size failed: %w", err)
    }
    
    // Записываем каждый элемент
    current := q.front
    for current != nil {
        // Длина строки (4 байта)
        strLen := uint32(len(current.data))
        err = binary.Write(writer, binary.LittleEndian, strLen)
        if err != nil {
            return fmt.Errorf("write string length failed: %w", err)
        }
        
        // Сама строка
        _, err = writer.WriteString(current.data)
        if err != nil {
            return fmt.Errorf("write string failed: %w", err)
        }
        
        current = current.next
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает очередь из бинарного файла
func (q *Queue) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем размер очереди
    var size uint32
    err = binary.Read(reader, binary.LittleEndian, &size)
    if err != nil {
        return fmt.Errorf("read size failed: %w", err)
    }
    
    // Очищаем текущую очередь
    q.Clear()
    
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
        
        // Добавляем в очередь
        q.Enqueue(string(buffer))
    }
    
    return nil
}