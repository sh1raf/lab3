package containers

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"io"
	"io/ioutil"
	"os""fmt"
	"io/ioutil"
)

// SerializeToFile сериализует список в JSON и сохраняет в файл
func (l *SLList) SerializeToFile(filename string) error {
	// Сериализуем в JSON
	data, err := l.Serialize()
	if err != nil {
		return fmt.Errorf("serialization failed: %w", err)
	}
	
	// Записываем в файл
	err = ioutil.WriteFile(filename, data, 0644)
	if err != nil {
		return fmt.Errorf("write file failed: %w", err)
	}
	
	return nil
}

// DeserializeFromFile читает файл и десериализует данные в текущий список
func (l *SLList) DeserializeFromFile(filename string) error {
	// Читаем файл
	data, err := ioutil.ReadFile(filename)
	if err != nil {
		return fmt.Errorf("read file failed: %w", err)
	}
	
	// Десериализуем
	if err := l.Deserialize(data); err != nil {
		return fmt.Errorf("deserialization failed: %w", err)
	}
	
	return nil
}

func SaveToFile(list *SLList, filename string) error {
	data, err := list.Serialize()
	if err != nil {
		return fmt.Errorf("serialization failed: %w", err)
	}
	
	err = ioutil.WriteFile(filename, data, 0644)
	if err != nil {
		return fmt.Errorf("write file failed: %w", err)
	}
	
	return nil
}

// LoadFromFile создает новый список и загружает данные из файла
func LoadFromFile(filename string) (*SLList, error) {
	list := NewSLList()
	if err := list.DeserializeFromFile(filename); err != nil {
		return nil, err
	}
	return list, nil
}

func (l *SLList) SaveToBinaryFile(filename string) error {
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

// LoadFromBinaryFile загружает список из бинарного файла (кастомный формат)
func (l *SLList) LoadFromBinaryFile(filename string) error {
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
	
	// Очищаем текущий список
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
		
		// Добавляем в список
		l.AddToTail(string(buffer))
	}
	
	return nil
}

// SaveToTextFile сохраняет структуру в текстовый файл
func SaveToTextFile(data []byte, filename string) error {
	err := ioutil.WriteFile(filename, data, 0644)
	if err != nil {
		return fmt.Errorf("write to text file failed: %w", err)
	}
	return nil
}

// LoadFromTextFile загружает данные из текстового файла
func LoadFromTextFile(filename string) ([]byte, error) {
	data, err := ioutil.ReadFile(filename)
	if err != nil {
		return nil, fmt.Errorf("read from text file failed: %w", err)
	}
	return data, nil
}