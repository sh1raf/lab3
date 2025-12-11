package containers

import (
	"encoding/json"
	"fmt"
	"strings"
)

type SLNode struct {
	value string
	next  *SLNode
}

type SLList struct {
	head *SLNode
	tail *SLNode
	size int
}

func NewSLList() *SLList {
	return &SLList{
		head: nil,
		tail: nil,
		size: 0,
	}
}

func (l *SLList) AddToHead(value string) {
	newNode := &SLNode{value: value}
	
	if l.head == nil {
		l.head = newNode
		l.tail = newNode
	} else {
		newNode.next = l.head
		l.head = newNode
	}
	l.size++
}

func (l *SLList) AddToTail(value string) {
	newNode := &SLNode{value: value}
	
	if l.tail == nil {
		l.head = newNode
		l.tail = newNode
	} else {
		l.tail.next = newNode
		l.tail = newNode
	}
	l.size++
}

func (l *SLList) AddBefore(targetValue, newValue string) error {
	if l.head == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head.value == targetValue {
		l.AddToHead(newValue)
		return nil
	}
	
	current := l.head
	for current.next != nil && current.next.value != targetValue {
		current = current.next
	}
	
	if current.next == nil {
		return fmt.Errorf("target value not found")
	}
	
	newNode := &SLNode{value: newValue}
	newNode.next = current.next
	current.next = newNode
	l.size++
	return nil
}

func (l *SLList) AddAfter(targetValue, newValue string) error {
	current := l.head
	for current != nil && current.value != targetValue {
		current = current.next
	}
	
	if current == nil {
		return fmt.Errorf("target value not found")
	}
	
	newNode := &SLNode{value: newValue}
	newNode.next = current.next
	current.next = newNode
	
	if current == l.tail {
		l.tail = newNode
	}
	l.size++
	return nil
}

func (l *SLList) RemoveHead() error {
	if l.head == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head == l.tail {
		l.head = nil
		l.tail = nil
	} else {
		l.head = l.head.next
	}
	l.size--
	return nil
}

func (l *SLList) RemoveTail() error {
	if l.tail == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head == l.tail {
		l.head = nil
		l.tail = nil
	} else {
		current := l.head
		for current.next != l.tail {
			current = current.next
		}
		current.next = nil
		l.tail = current
	}
	l.size--
	return nil
}

func (l *SLList) RemoveByValue(value string) error {
	if l.head == nil {
		return fmt.Errorf("list is empty")
	}
	
	if l.head.value == value {
		return l.RemoveHead()
	}
	
	current := l.head
	for current.next != nil && current.next.value != value {
		current = current.next
	}
	
	if current.next == nil {
		return fmt.Errorf("value not found")
	}
	
	if current.next == l.tail {
		l.tail = current
	}
	current.next = current.next.next
	l.size--
	return nil
}

func (l *SLList) Find(value string) *SLNode {
	current := l.head
	for current != nil {
		if current.value == value {
			return current
		}
		current = current.next
	}
	return nil
}

func (l *SLList) Contains(value string) bool {
	return l.Find(value) != nil
}

func (l *SLList) Size() int {
	return l.size
}

func (l *SLList) IsEmpty() bool {
	return l.size == 0
}

func (l *SLList) Clear() {
	l.head = nil
	l.tail = nil
	l.size = 0
}


func (l *SLList) String() string {
	if l.head == nil {
		return "[]"
	}
	
	var sb strings.Builder
	sb.WriteString("[")
	
	current := l.head
	for current != nil {
		sb.WriteString(current.value)
		if current.next != nil {
			sb.WriteString(" -> ")
		}
		current = current.next
	}
	sb.WriteString("]")
	return sb.String()
}

func (l *SLList) Serialize() ([]byte, error) {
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

func (l *SLList) Deserialize(data []byte) error {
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