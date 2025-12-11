// containers/bst.go (бинарное дерево поиска)
package containers

import (
    // добавьте эти импорты
    "bufio"
    "encoding/binary"
    "io"
    "io/ioutil"
    "os"
)

// BSTNode - узел бинарного дерева поиска
type BSTNode struct {
	Value string  `json:"value"`
	Left  *BSTNode `json:"left,omitempty"`
	Right *BSTNode `json:"right,omitempty"`
}

// BinarySearchTree - бинарное дерево поиска
type BinarySearchTree struct {
	root *BSTNode
	size int
}

// NewBinarySearchTree создает новое бинарное дерево поиска
func NewBinarySearchTree() *BinarySearchTree {
	return &BinarySearchTree{
		root: nil,
		size: 0,
	}
}

// Insert вставляет значение в дерево
func (bst *BinarySearchTree) Insert(value string) {
	if bst.root == nil {
		bst.root = &BSTNode{Value: value}
		bst.size++
		return
	}
	
	bst.insertNode(bst.root, value)
}

func (bst *BinarySearchTree) insertNode(node *BSTNode, value string) {
	if value < node.Value {
		if node.Left == nil {
			node.Left = &BSTNode{Value: value}
			bst.size++
		} else {
			bst.insertNode(node.Left, value)
		}
	} else if value > node.Value {
		if node.Right == nil {
			node.Right = &BSTNode{Value: value}
			bst.size++
		} else {
			bst.insertNode(node.Right, value)
		}
	}
	// Если значение равно, ничего не делаем (без дубликатов)
}

// Search ищет значение в дереве
func (bst *BinarySearchTree) Search(value string) bool {
	return bst.searchNode(bst.root, value)
}

func (bst *BinarySearchTree) searchNode(node *BSTNode, value string) bool {
	if node == nil {
		return false
	}
	
	if value == node.Value {
		return true
	} else if value < node.Value {
		return bst.searchNode(node.Left, value)
	} else {
		return bst.searchNode(node.Right, value)
	}
}

// Remove удаляет значение из дерева
func (bst *BinarySearchTree) Remove(value string) bool {
	if bst.root == nil {
		return false
	}
	
	var removed bool
	bst.root, removed = bst.removeNode(bst.root, value)
	if removed {
		bst.size--
	}
	return removed
}

func (bst *BinarySearchTree) removeNode(node *BSTNode, value string) (*BSTNode, bool) {
	if node == nil {
		return nil, false
	}
	
	if value < node.Value {
		var removed bool
		node.Left, removed = bst.removeNode(node.Left, value)
		return node, removed
	} else if value > node.Value {
		var removed bool
		node.Right, removed = bst.removeNode(node.Right, value)
		return node, removed
	} else {
		// Нашли узел для удаления
		if node.Left == nil {
			return node.Right, true
		} else if node.Right == nil {
			return node.Left, true
		} else {
			// У узла есть оба потомка
			minRight := bst.findMin(node.Right)
			node.Value = minRight.Value
			node.Right, _ = bst.removeNode(node.Right, minRight.Value)
			return node, true
		}
	}
}

func (bst *BinarySearchTree) findMin(node *BSTNode) *BSTNode {
	current := node
	for current.Left != nil {
		current = current.Left
	}
	return current
}

// InOrder обход дерева в порядке возрастания
func (bst *BinarySearchTree) InOrder() []string {
	var result []string
	bst.inOrderTraversal(bst.root, &result)
	return result
}

func (bst *BinarySearchTree) inOrderTraversal(node *BSTNode, result *[]string) {
	if node == nil {
		return
	}
	
	bst.inOrderTraversal(node.Left, result)
	*result = append(*result, node.Value)
	bst.inOrderTraversal(node.Right, result)
}

// PreOrder прямой обход дерева
func (bst *BinarySearchTree) PreOrder() []string {
	var result []string
	bst.preOrderTraversal(bst.root, &result)
	return result
}

func (bst *BinarySearchTree) preOrderTraversal(node *BSTNode, result *[]string) {
	if node == nil {
		return
	}
	
	*result = append(*result, node.Value)
	bst.preOrderTraversal(node.Left, result)
	bst.preOrderTraversal(node.Right, result)
}

// PostOrder обратный обход дерева
func (bst *BinarySearchTree) PostOrder() []string {
	var result []string
	bst.postOrderTraversal(bst.root, &result)
	return result
}

func (bst *BinarySearchTree) postOrderTraversal(node *BSTNode, result *[]string) {
	if node == nil {
		return
	}
	
	bst.postOrderTraversal(node.Left, result)
	bst.postOrderTraversal(node.Right, result)
	*result = append(*result, node.Value)
}

// Size возвращает количество элементов
func (bst *BinarySearchTree) Size() int {
	return bst.size
}

// IsEmpty проверяет, пусто ли дерево
func (bst *BinarySearchTree) IsEmpty() bool {
	return bst.size == 0
}

// Clear очищает дерево
func (bst *BinarySearchTree) Clear() {
	bst.root = nil
	bst.size = 0
}

// Height возвращает высоту дерева
func (bst *BinarySearchTree) Height() int {
	return bst.calculateHeight(bst.root)
}

func (bst *BinarySearchTree) calculateHeight(node *BSTNode) int {
	if node == nil {
		return 0
	}
	
	leftHeight := bst.calculateHeight(node.Left)
	rightHeight := bst.calculateHeight(node.Right)
	
	if leftHeight > rightHeight {
		return leftHeight + 1
	}
	return rightHeight + 1
}

// String возвращает строковое представление дерева
func (bst *BinarySearchTree) String() string {
	if bst.root == nil {
		return "Empty tree"
	}
	
	var sb strings.Builder
	bst.printTree(bst.root, 0, &sb)
	return sb.String()
}

func (bst *BinarySearchTree) printTree(node *BSTNode, depth int, sb *strings.Builder) {
	if node == nil {
		return
	}
	
	bst.printTree(node.Right, depth+1, sb)
	
	for i := 0; i < depth; i++ {
		sb.WriteString("    ")
	}
	sb.WriteString(node.Value)
	sb.WriteString("\n")
	
	bst.printTree(node.Left, depth+1, sb)
}

// Serialize сериализует дерево в JSON
func (bst *BinarySearchTree) Serialize() ([]byte, error) {
	return json.Marshal(bst.root)
}

// Deserialize десериализует дерево из JSON
func (bst *BinarySearchTree) Deserialize(data []byte) error {
	var root *BSTNode
	if err := json.Unmarshal(data, &root); err != nil {
		return err
	}
	
	bst.root = root
	// Пересчитываем размер
	bst.size = bst.countNodes(root)
	return nil
}

func (bst *BinarySearchTree) countNodes(node *BSTNode) int {
	if node == nil {
		return 0
	}
	return 1 + bst.countNodes(node.Left) + bst.countNodes(node.Right)
}

// SerializeToFile сериализует дерево в JSON и сохраняет в файл
func (bst *BinarySearchTree) SerializeToFile(filename string) error {
    data, err := bst.Serialize()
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
func (bst *BinarySearchTree) DeserializeFromFile(filename string) error {
    data, err := ioutil.ReadFile(filename)
    if err != nil {
        return fmt.Errorf("read file failed: %w", err)
    }
    
    if err := bst.Deserialize(data); err != nil {
        return fmt.Errorf("deserialization failed: %w", err)
    }
    
    return nil
}

// SaveToBinaryFile сохраняет дерево в бинарный файл (pre-order обход)
func (bst *BinarySearchTree) SaveToBinaryFile(filename string) error {
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("create file failed: %w", err)
    }
    defer file.Close()
    
    writer := bufio.NewWriter(file)
    
    // Собираем элементы в pre-order порядке
    elements := bst.PreOrder()
    
    // Записываем количество элементов (4 байта)
    err = binary.Write(writer, binary.LittleEndian, uint32(len(elements)))
    if err != nil {
        return fmt.Errorf("write count failed: %w", err)
    }
    
    // Записываем каждый элемент
    for _, value := range elements {
        // Длина строки (4 байта)
        strLen := uint32(len(value))
        err = binary.Write(writer, binary.LittleEndian, strLen)
        if err != nil {
            return fmt.Errorf("write string length failed: %w", err)
        }
        
        // Сама строка
        _, err = writer.WriteString(value)
        if err != nil {
            return fmt.Errorf("write string failed: %w", err)
        }
    }
    
    return writer.Flush()
}

// LoadFromBinaryFile загружает дерево из бинарного файла
func (bst *BinarySearchTree) LoadFromBinaryFile(filename string) error {
    file, err := os.Open(filename)
    if err != nil {
        return fmt.Errorf("open file failed: %w", err)
    }
    defer file.Close()
    
    reader := bufio.NewReader(file)
    
    // Читаем количество элементов
    var count uint32
    err = binary.Read(reader, binary.LittleEndian, &count)
    if err != nil {
        return fmt.Errorf("read count failed: %w", err)
    }
    
    // Читаем элементы
    elements := make([]string, 0, count)
    for i := uint32(0); i < count; i++ {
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
        
        elements = append(elements, string(buffer))
    }
    
    // Очищаем дерево и вставляем элементы
    bst.Clear()
    for _, value := range elements {
        bst.Insert(value)
    }
    
    return nil
}