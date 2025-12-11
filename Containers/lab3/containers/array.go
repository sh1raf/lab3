package containers

import (
    // добавьте эти импорты
    "bufio"
    "encoding/binary"
    "io"
    "io/ioutil"
    "os"
)

type Array struct {
	data     []string
	capacity int
	size     int
}

func NewArray(initialCapacity int) *Array {
	if initialCapacity <= 0 {
		initialCapacity = 10
	}
	return &Array{
		data:     make([]string, initialCapacity),
		capacity: initialCapacity,
		size:     0,
	}
}

func (a *Array) resize() {
	newCapacity := a.capacity * 2
	newData := make([]string, newCapacity)
	copy(newData, a.data)
	a.data = newData
	a.capacity = newCapacity
}

func (a *Array) Append(value string) {
	if a.size == a.capacity {
		a.resize()
	}
	a.data[a.size] = value
	a.size++
}

func (a *Array) InsertAt(index int, value string) error {
	if index < 0 || index > a.size {
		return fmt.Errorf("index out of range")
	}
	
	if a.size == a.capacity {
		a.resize()
	}
	
	for i := a.size; i > index; i-- {
		a.data[i] = a.data[i-1]
	}
	
	a.data[index] = value
	a.size++
	return nil
}

func (a *Array) GetAt(index int) (string, error) {
	if index < 0 || index >= a.size {
		return "", fmt.Errorf("index out of range")
	}
	return a.data[index], nil
}

func (a *Array) RemoveAt(index int) error {
	if index < 0 || index >= a.size {
		return fmt.Errorf("index out of range")
	}
	
	for i := index; i < a.size-1; i++ {
		a.data[i] = a.data[i+1]
	}
	a.size--
	return nil
}

func (a *Array) SetAt(index int, value string) error {
	if index < 0 || index >= a.size {
		return fmt.Errorf("index out of range")
	}
	a.data[index] = value
	return nil
}

func (a *Array) Find(value string) (int, bool) {
	for i := 0; i < a.size; i++ {
		if a.data[i] == value {
			return i, true
		}
	}
	return -1, false
}

func (a *Array) Contains(value string) bool {
	_, found := a.Find(value)
	return found
}

func (a *Array) Size() int {
	return a.size
}

func (a *Array) Capacity() int {
	return a.capacity
}

func (a *Array) IsEmpty() bool {
	return a.size == 0
}

func (a *Array) Clear() {
	a.data = make([]string, a.capacity)
	a.size = 0
}

func (a *Array) String() string {
	if a.size == 0 {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	for i := 0; i < a.size; i++ {
		sb.WriteString(a.data[i])
		if i < a.size-1 {
			sb.WriteString(", ")
		}
	}
	sb.WriteString("]")
	return sb.String()
}

func (a *Array) Serialize() ([]byte, error) {
	type ArrayData struct {
		Data []string `json:"data"`
		Size int      `json:"size"`
	}
	
	data := ArrayData{
		Data: a.data[:a.size],
		Size: a.size,
	}
	
	return json.Marshal(data)
}

func (a *Array) Deserialize(data []byte) error {
	type ArrayData struct {
		Data []string `json:"data"`
		Size int      `json:"size"`
	}
	
	var ad ArrayData
	if err := json.Unmarshal(data, &ad); err != nil {
		return err
	}
	
	a.data = make([]string, len(ad.Data))
	copy(a.data, ad.Data)
	a.size = ad.Size
	a.capacity = len(ad.Data)
	
	return nil
}

// SerializeToFile сериализует массив в JSON и сохраняет в файл
func (a *Array) SerializeToFile(filename string) error {
    data, err := a.Serialize()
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
func (a *Array) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := a.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет массив в бинарный файл
func (a *Array) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Записываем размер массива (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(a.size))
    if err != nil {
        return fmt.Errorf("write size failed: %w", err)
    }
    
    // Записываем каждый элемент
    for i := 0; i < a.size; i++ {
        // Длина строки (4 байта)
        strLen := uint32(len(a.data[i]))
        err = binary.Write(writer, binary.LittleEndian, strLen)
        if err != nil {
            return fmt.Errorf("write string length failed: %w", err)
        }
        
        // Сама строка
        _, err = writer.WriteString(a.data[i])
        if err != nil {
            return fmt.Errorf("write string failed: %w", err)
        }
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает массив из бинарного файла
func (a *Array) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем размер массива
    var size uint32
    err = binary.Read(reader, binary.LittleEndian, &size)
    if err != nil {
        return fmt.Errorf("read size failed: %w", err)
    }
    
    // Очищаем массив
    a.Clear()
    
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
        
        // Добавляем в массив
        a.Append(string(buffer))
    }
    
    return nil
}