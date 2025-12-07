package mainimport (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

// ---------- ARRAY ----------
type MyArray struct {
	data     []string
	capacity int
	length   int
}

func NewMyArray(cap int) *MyArray {
	if cap < 1 {
		cap = 8
	}
	return &MyArray{
		data:     make([]string, cap),
		capacity: cap,
		length:   0,
	}
}

func (a *MyArray) PushBack(val string) {
	if a.length == a.capacity {
		a.Resize(a.capacity * 2)
	}
	a.data[a.length] = val
	a.length++
}

func (a *MyArray) Insert(idx int, val string) {
	if idx > a.length || idx < 0 {
		panic("insert: out of range")
	}
	if a.length == a.capacity {
		a.Resize(a.capacity * 2)
	}
	a.data = append(a.data[:idx+1], a.data[idx:a.length]...)
	a.data[idx] = val
	a.length++
}

func (a *MyArray) Remove(idx int) {
	if idx >= a.length || idx < 0 {
		panic("remove: out of range")
	}
	copy(a.data[idx:], a.data[idx+1:a.length])
	a.length--
}

func (a *MyArray) At(idx int) string {
	if idx >= a.length || idx < 0 {
		panic("at: out of range")
	}
	return a.data[idx]
}

func (a *MyArray) Set(idx int, val string) {
	if idx >= a.length || idx < 0 {
		panic("set: out of range")
	}
	a.data[idx] = val
}

func (a *MyArray) Print() {
	fmt.Print("[")
	for i := 0; i < a.length; i++ {
		fmt.Print(a.data[i])
		if i+1 < a.length {
			fmt.Print(", ")
		}
	}
	fmt.Println("]")
}

func (a *MyArray) Resize(newcap int) {
	nd := make([]string, newcap)
	copy(nd, a.data[:a.length])
	a.data = nd
	a.capacity = newcap
}

func (a *MyArray) Serialize() string {
	var sb strings.Builder
	sb.WriteString(strconv.Itoa(a.length) + "\n")
	for i := 0; i < a.length; i++ {
		sb.WriteString(a.data[i] + "\n")
	}
	return sb.String()
}

func (a *MyArray) Deserialize(s string) {
	lines := strings.Split(s, "\n")
	if len(lines) < 1 {
		return
	}
	length, _ := strconv.Atoi(lines[0])
	if length > a.capacity {
		a.Resize(length)
	}
	a.length = length
	for i := 0; i < length; i++ {
		if i+1 < len(lines) {
			a.data[i] = lines[i+1]
		}
	}
}

// ---------- FORWARD LIST ----------
type FNode struct {
	val  string
	next *FNode
}

type ForwardList struct {
	head *FNode
}

func NewForwardList() *ForwardList { return &ForwardList{nil} }

func (fl *ForwardList) PushFront(v string) {
	n := &FNode{val: v, next: fl.head}
	fl.head = n
}

func (fl *ForwardList) PushBack(v string) {
	n := &FNode{val: v}
	if fl.head == nil {
		fl.head = n
		return
	}
	cur := fl.head
	for cur.next != nil {
		cur = cur.next
	}
	cur.next = n
}

func (fl *ForwardList) PopFront() {
	if fl.head == nil {
		return
	}
	fl.head = fl.head.next
}

func (fl *ForwardList) PopBack() {
	if fl.head == nil {
		return
	}
	if fl.head.next == nil {
		fl.head = nil
		return
	}
	cur := fl.head
	for cur.next.next != nil {
		cur = cur.next
	}
	cur.next = nil
}

func (fl *ForwardList) RemoveByValue(v string) {
	for fl.head != nil && fl.head.val == v {
		fl.PopFront()
	}
	cur := fl.head
	for cur != nil && cur.next != nil {
		if cur.next.val == v {
			cur.next = cur.next.next
		} else {
			cur = cur.next
		}
	}
}

func (fl *ForwardList) Find(v string) bool {
	cur := fl.head
	for cur != nil {
		if cur.val == v {
			return true
		}
		cur = cur.next
	}
	return false
}

func (fl *ForwardList) InsertAfter(after, val string) {
	cur := fl.head
	for cur != nil {
		if cur.val == after {
			n := &FNode{val: val, next: cur.next}
			cur.next = n
			return
		}
		cur = cur.next
	}
}

func (fl *ForwardList) InsertBefore(before, val string) {
	if fl.head == nil {
		return
	}
	if fl.head.val == before {
		fl.PushFront(val)
		return
	}
	prev := fl.head
	cur := fl.head.next
	for cur != nil {
		if cur.val == before {
			n := &FNode{val: val, next: cur}
			prev.next = n
			return
		}
		prev = cur
		cur = cur.next
	}
}

func (fl *ForwardList) RemoveAfter(after string) {
	cur := fl.head
	for cur != nil && cur.next != nil {
		if cur.val == after {
			cur.next = cur.next.next
			return
		}
		cur = cur.next
	}
}

func (fl *ForwardList) RemoveBefore(before string) {
	if fl.head == nil || fl.head.next == nil {
		return
	}
	if fl.head.next.val == before {
		fl.PopFront()
		return
	}
	prevprev := fl.head
	prev := fl.head.next
	cur := prev.next
	for cur != nil {
		if cur.val == before {
			prevprev.next = cur
			return
		}
		prevprev = prev
		prev = cur
		cur = cur.next
	}
}

func (fl *ForwardList) Print() {
	cur := fl.head
	fmt.Print("[")
	for cur != nil {
		fmt.Print(cur.val)
		if cur.next != nil {
			fmt.Print("->")
		}
		cur = cur.next
	}
	fmt.Println("]")
}

func (fl *ForwardList) Serialize() string {
	var sb strings.Builder
	for cur := fl.head; cur != nil; cur = cur.next {
		sb.WriteString(cur.val + "\n")
	}
	return sb.String()
}

func (fl *ForwardList) Deserialize(s string) {
	fl.head = nil
	lines := strings.Split(s, "\n")
	for _, line := range lines {
		if line != "" {
			fl.PushBack(line)
		}
	}
}

// ---------- LIST (Doubly) ----------
type LNode struct {
	val  string
	next *LNode
	prev *LNode
}

type List struct {
	head *LNode
	tail *LNode
}

func NewList() *List { return &List{nil, nil} }

func (l *List) PushFront(v string) {
	n := &LNode{val: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
}

func (l *List) PushBack(v string) {
	n := &LNode{val: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	}
	l.tail = n
	if l.head == nil {
		l.head = n
	}
}

func (l *List) PopFront() {
	if l.head == nil {
		return
	}
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
}

func (l *List) PopBack() {
	if l.tail == nil {
		return
	}
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
}

func (l *List) RemoveByValue(v string) {
	cur := l.head
	for cur != nil {
		if cur.val == v {
			if cur.prev != nil {
				cur.prev.next = cur.next
			} else {
				l.head = cur.next
			}
			if cur.next != nil {
				cur.next.prev = cur.prev
			} else {
				l.tail = cur.prev
			}
			cur = cur.next
		} else {
			cur = cur.next
		}
	}
}

func (l *List) Find(v string) bool {
	cur := l.head
	for cur != nil {
		if cur.val == v {
			return true
		}
		cur = cur.next
	}
	return false
}

func (l *List) InsertAfter(after, val string) {
	cur := l.head
	for cur != nil {
		if cur.val == after {
			n := &LNode{val: val, prev: cur, next: cur.next}
			if cur.next != nil {
				cur.next.prev = n
			}
			cur.next = n
			if cur == l.tail {
				l.tail = n
			}
			return
		}
		cur = cur.next
	}
}

func (l *List) InsertBefore(before, val string) {
	cur := l.head
	for cur != nil {
		if cur.val == before {
			n := &LNode{val: val, next: cur, prev: cur.prev}
			if cur.prev != nil {
				cur.prev.next = n
			}
			cur.prev = n
			if cur == l.head {
				l.head = n
			}
			return
		}
		cur = cur.next
	}
}

func (l *List) RemoveAfter(after string) {
	cur := l.head
	for cur != nil && cur.next != nil {
		if cur.val == after {
			t := cur.next
			cur.next = t.next
			if t.next != nil {
				t.next.prev = cur
			}
			if t == l.tail {
				l.tail = cur
			}
			return
		}
		cur = cur.next
	}
}

func (l *List) RemoveBefore(before string) {
	cur := l.head
	for cur != nil {
		if cur.val == before && cur.prev != nil {
			t := cur.prev
			cur.prev = t.prev
			if t.prev != nil {
				t.prev.next = cur
			}
			if t == l.head {
				l.head = cur
			}
			return
		}
		cur = cur.next
	}
}

func (l *List) Print() {
	cur := l.head
	fmt.Print("[")
	for cur != nil {
		fmt.Print(cur.val)
		if cur.next != nil {
			fmt.Print("<->")
		}
		cur = cur.next
	}
	fmt.Println("]")
}

func (l *List) Serialize() string {
	var sb strings.Builder
	for cur := l.head; cur != nil; cur = cur.next {
		sb.WriteString(cur.val + "\n")
	}
	return sb.String()
}

func (l *List) Deserialize(s string) {
	l.head, l.tail = nil, nil
	lines := strings.Split(s, "\n")
	for _, line := range lines {
		if line != "" {
			l.PushBack(line)
		}
	}
}

// ---------- STACK ----------
type StackNode struct {
	val  string
	next *StackNode
}

type Stack struct {
	top *StackNode
}

func NewStack() *Stack { return &Stack{nil} }

func (s *Stack) Push(v string) {
	n := &StackNode{val: v, next: s.top}
	s.top = n
}

func (s *Stack) Pop() string {
	if s.top == nil {
		panic("pop: empty stack")
	}
	v := s.top.val
	s.top = s.top.next
	return v
}

func (s *Stack) Print() {
	cur := s.top
	fmt.Print("[")
	for cur != nil {
		fmt.Print(cur.val)
		if cur.next != nil {
			fmt.Print(", ")
		}
		cur = cur.next
	}
	fmt.Println("]")
}

func (s *Stack) Serialize() string {
	var sb strings.Builder
	cur := s.top
	var lines []string
	for cur != nil {
		lines = append(lines, cur.val)
		cur = cur.next
	}
	for i := len(lines) - 1; i >= 0; i-- {
		sb.WriteString(lines[i] + "\n")
	}
	return sb.String()
}

func (s *Stack) Deserialize(str string) {
	s.top = nil
	lines := strings.Split(str, "\n")
	for i := len(lines) - 1; i >= 0; i-- {
		if lines[i] != "" {
			s.Push(lines[i])
		}
	}
}

// ---------- QUEUE ----------
type QueueNode struct {
	val  string
	next *QueueNode
}

type Queue struct {
	front *QueueNode
	back  *QueueNode
}

func NewQueue() *Queue { return &Queue{nil, nil} }

func (q *Queue) Push(v string) {
	n := &QueueNode{val: v}
	if q.back != nil {
		q.back.next = n
	} else {
		q.front = n
	}
	q.back = n
}

func (q *Queue) Pop() string {
	if q.front == nil {
		panic("pop: empty queue")
	}
	v := q.front.val
	q.front = q.front.next
	if q.front == nil {
		q.back = nil
	}
	return v
}

func (q *Queue) Print() {
	cur := q.front
	fmt.Print("[")
	for cur != nil {
		fmt.Print(cur.val)
		if cur.next != nil {
			fmt.Print(", ")
		}
		cur = cur.next
	}
	fmt.Println("]")
}

func (q *Queue) Serialize() string {
	var sb strings.Builder
	for cur := q.front; cur != nil; cur = cur.next {
		sb.WriteString(cur.val + "\n")
	}
	return sb.String()
}

func (q *Queue) Deserialize(str string) {
	q.front, q.back = nil, nil
	lines := strings.Split(str, "\n")
	for _, line := range lines {
		if line != "" {
			q.Push(line)
		}
	}
}

// ---------- AVL TREE ----------
type AVLNode struct {
	val    string
	left   *AVLNode
	right  *AVLNode
	height int
}

func NewAVLNode(v string) *AVLNode {
	return &AVLNode{val: v, height: 1}
}

type AVLTree struct {
	root *AVLNode
}

func NewAVLTree() *AVLTree { return &AVLTree{nil} }

func heightNode(n *AVLNode) int {
	if n == nil {
		return 0
	}
	return n.height
}

func balance(n *AVLNode) int {
	if n == nil {
		return 0
	}
	return heightNode(n.left) - heightNode(n.right)
}

func rightRotate(y *AVLNode) *AVLNode {
	x := y.left
	T2 := x.right
	x.right = y
	y.left = T2
	y.height = max(heightNode(y.left), heightNode(y.right)) + 1
	x.height = max(heightNode(x.left), heightNode(x.right)) + 1
	return x
}

func leftRotate(x *AVLNode) *AVLNode {
	y := x.right
	T2 := y.left
	y.left = x
	x.right = T2
	x.height = max(heightNode(x.left), heightNode(x.right)) + 1
	y.height = max(heightNode(y.left), heightNode(y.right)) + 1
	return y
}

func insertAVL(n *AVLNode, v string) *AVLNode {
	if n == nil {
		return NewAVLNode(v)
	}
	if v < n.val {
		n.left = insertAVL(n.left, v)
	} else if v > n.val {
		n.right = insertAVL(n.right, v)
	} else {
		return n
	}
	n.height = max(heightNode(n.left), heightNode(n.right)) + 1
	b := balance(n)
	if b > 1 && v < n.left.val {
		return rightRotate(n)
	}
	if b < -1 && v > n.right.val {
		return leftRotate(n)
	}
	if b > 1 && v > n.left.val {
		n.left = leftRotate(n.left)
		return rightRotate(n)
	}
	if b < -1 && v < n.right.val {
		n.right = rightRotate(n.right)
		return leftRotate(n)
	}
	return n
}

func (t *AVLTree) Insert(v string) {
	t.root = insertAVL(t.root, v)
}

func removeAVL(root *AVLNode, key string) *AVLNode {
	if root == nil {
		return root
	}
	if key < root.val {
		root.left = removeAVL(root.left, key)
	} else if key > root.val {
		root.right = removeAVL(root.right, key)
	} else {
		if root.left == nil || root.right == nil {
			var temp *AVLNode
			if root.left != nil {
				temp = root.left
			} else {
				temp = root.right
			}
			if temp == nil {
				root = nil
			} else {
				*root = *temp
			}
		} else {
			temp := root.right
			for temp.left != nil {
				temp = temp.left
			}
			root.val = temp.val
			root.right = removeAVL(root.right, temp.val)
		}
	}
	if root == nil {
		return root
	}
	root.height = max(heightNode(root.left), heightNode(root.right)) + 1
	b := balance(root)
	if b > 1 && balance(root.left) >= 0 {
		return rightRotate(root)
	}
	if b > 1 && balance(root.left) < 0 {
		root.left = leftRotate(root.left)
		return rightRotate(root)
	}
	if b < -1 && balance(root.right) <= 0 {
		return leftRotate(root)
	}
	if b < -1 && balance(root.right) > 0 {
		root.right = rightRotate(root.right)
		return leftRotate(root)
	}
	return root
}

func (t *AVLTree) Remove(key string) {
	t.root = removeAVL(t.root, key)
}

func findAVL(n *AVLNode, v string) bool {
	if n == nil {
		return false
	}
	if v == n.val {
		return true
	}
	if v < n.val {
		return findAVL(n.left, v)
	}
	return findAVL(n.right, v)
}

func (t *AVLTree) Find(v string) bool {
	return findAVL(t.root, v)
}

func printRec(n *AVLNode, d int) {
	if n == nil {
		return
	}
	printRec(n.right, d+1)
	for i := 0; i < d; i++ {
		fmt.Print("  ")
	}
	fmt.Println(n.val)
	printRec(n.left, d+1)
}

func (t *AVLTree) Print() {
	printRec(t.root, 0)
}

func serializeRecAVL(sb *strings.Builder, n *AVLNode) {
	if n == nil {
		sb.WriteString("#\n")
		return
	}
	sb.WriteString(n.val + "\n")
	serializeRecAVL(sb, n.left)
	serializeRecAVL(sb, n.right)
}

func (t *AVLTree) Serialize() string {
	var sb strings.Builder
	serializeRecAVL(&sb, t.root)
	return sb.String()
}

func deserializeRecAVL(lines []string, idx *int) *AVLNode {
	if *idx >= len(lines) {
		return nil
	}
	line := lines[*idx]
	*idx++
	if line == "#" {
		return nil
	}
	n := NewAVLNode(line)
	n.left = deserializeRecAVL(lines, idx)
	n.right = deserializeRecAVL(lines, idx)
	n.height = max(heightNode(n.left), heightNode(n.right)) + 1
	return n
}

func (t *AVLTree) Deserialize(s string) {
	lines := strings.Split(s, "\n")
	idx := 0
	t.root = deserializeRecAVL(lines, &idx)
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

// ---------- DBMS ----------
type DSKind int

const (
	ARRAY DSKind = iota
	FLIST
	LLIST
	STACK
	QUEUE
	AVL
)

type DSRecord struct {
	name string
	kind DSKind
	ptr  interface{}
}

type DBMS struct {
	recs  []DSRecord
	count int
}

func NewDBMS() *DBMS {
	return &DBMS{recs: make([]DSRecord, 0, 64), count: 0}
}

func (db *DBMS) Clear() {
	db.recs = db.recs[:0]
	db.count = 0
}

func (db *DBMS) Find(name string) int {
	for i := 0; i < db.count; i++ {
		if db.recs[i].name == name {
			return i
		}
	}
	return -1
}

func (db *DBMS) Add(name string, kind DSKind) *DSRecord {
	var ptr interface{}
	switch kind {
	case ARRAY:
		ptr = NewMyArray(8)
	case FLIST:
		ptr = NewForwardList()
	case LLIST:
		ptr = NewList()
	case STACK:
		ptr = NewStack()
	case QUEUE:
		ptr = NewQueue()
	case AVL:
		ptr = NewAVLTree()
	}
	rec := DSRecord{name, kind, ptr}
	db.recs = append(db.recs, rec)
	db.count++
	return &db.recs[db.count-1]
}

func (db *DBMS) Execute(query string) {
	tokens := split(query, ' ')
	if len(tokens) == 0 {
		return
	}
	cmd := tokens[0]
	switch cmd {
	// ARRAY
	case "MPUSH":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		var arr *MyArray
		if idx == -1 {
			arr = db.Add(tokens[1], ARRAY).ptr.(*MyArray)
		} else {
			arr = db.recs[idx].ptr.(*MyArray)
		}
		arr.PushBack(tokens[2])
	case "MINSERT":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		arr := db.recs[idx].ptr.(*MyArray)
		pos, _ := strconv.Atoi(tokens[2])
		arr.Insert(pos, tokens[3])
	case "MDEL":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		arr := db.recs[idx].ptr.(*MyArray)
		pos, _ := strconv.Atoi(tokens[2])
		arr.Remove(pos)
	case "MSET":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		arr := db.recs[idx].ptr.(*MyArray)
		pos, _ := strconv.Atoi(tokens[2])
		arr.Set(pos, tokens[3])
	case "MGET":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		arr := db.recs[idx].ptr.(*MyArray)
		pos, _ := strconv.Atoi(tokens[2])
		var v string
		defer func() {
			if r := recover(); r != nil {
				v = "<ERR>"
			}
			fmt.Println(v)
		}()
		v = arr.At(pos)
	case "MPRINT":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		arr := db.recs[idx].ptr.(*MyArray)
		arr.Print()
	// FORWARD LIST
	case "FPUSH":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		var fl *ForwardList
		if idx == -1 {
			fl = db.Add(tokens[1], FLIST).ptr.(*ForwardList)
		} else {
			fl = db.recs[idx].ptr.(*ForwardList)
		}
		if tokens[2] == "HEAD" {
			fl.PushFront(tokens[3])
		} else if tokens[2] == "TAIL" {
			fl.PushBack(tokens[3])
		}
	case "FDEL":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		if tokens[2] == "HEAD" {
			fl.PopFront()
		} else if tokens[2] == "VAL" && len(tokens) > 3 {
			fl.RemoveByValue(tokens[3])
		}
	case "FGET":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		if tokens[2] == "VAL" {
			if fl.Find(tokens[3]) {
				fmt.Println("TRUE")
			} else {
				fmt.Println("FALSE")
			}
		}
	case "FPUSH_AFTER":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		fl.InsertAfter(tokens[2], tokens[3])
	case "FPUSH_BEFORE":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		fl.InsertBefore(tokens[2], tokens[3])
	case "FDEL_AFTER":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		fl.RemoveAfter(tokens[2])
	case "FDEL_BEFORE":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		fl.RemoveBefore(tokens[2])
	case "FDEL_TAIL":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		fl := db.recs[idx].ptr.(*ForwardList)
		fl.PopBack()
	// LIST (Doubly)
	case "LPUSH":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		var l *List
		if idx == -1 {
			l = db.Add(tokens[1], LLIST).ptr.(*List)
		} else {
			l = db.recs[idx].ptr.(*List)
		}
		if tokens[2] == "HEAD" {
			l.PushFront(tokens[3])
		} else if tokens[2] == "TAIL" {
			l.PushBack(tokens[3])
		}
	case "LDEL":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		if tokens[2] == "HEAD" {
			l.PopFront()
		} else if tokens[2] == "TAIL" {
			l.PopBack()
		} else if tokens[2] == "VAL" && len(tokens) > 3 {
			l.RemoveByValue(tokens[3])
		}
	case "LGET":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		if tokens[2] == "VAL" {
			if l.Find(tokens[3]) {
				fmt.Println("TRUE")
			} else {
				fmt.Println("FALSE")
			}
		}
	case "LPUSH_AFTER":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		l.InsertAfter(tokens[2], tokens[3])
	case "LPUSH_BEFORE":
		if len(tokens) < 4 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		l.InsertBefore(tokens[2], tokens[3])
	case "LDEL_AFTER":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		l.RemoveAfter(tokens[2])
	case "LDEL_BEFORE":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		l := db.recs[idx].ptr.(*List)
		l.RemoveBefore(tokens[2])
	// STACK
	case "SPUSH":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		var s *Stack
		if idx == -1 {
			s = db.Add(tokens[1], STACK).ptr.(*Stack)
		} else {
			s = db.recs[idx].ptr.(*Stack)
		}
		s.Push(tokens[2])
	case "SPOP":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		s := db.recs[idx].ptr.(*Stack)
		s.Pop()
	case "SPRINT":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		s := db.recs[idx].ptr.(*Stack)
		s.Print()
	// QUEUE
	case "QPUSH":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		var q *Queue
		if idx == -1 {
			q = db.Add(tokens[1], QUEUE).ptr.(*Queue)
		} else {
			q = db.recs[idx].ptr.(*Queue)
		}
		q.Push(tokens[2])
	case "QPOP":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		q := db.recs[idx].ptr.(*Queue)
		q.Pop()
	case "QPRINT":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		q := db.recs[idx].ptr.(*Queue)
		q.Print()
	// AVL TREE
	case "TINSERT":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		var t *AVLTree
		if idx == -1 {
			t = db.Add(tokens[1], AVL).ptr.(*AVLTree)
		} else {
			t = db.recs[idx].ptr.(*AVLTree)
		}
		t.Insert(tokens[2])
	case "TDEL":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		t := db.recs[idx].ptr.(*AVLTree)
		t.Remove(tokens[2])
	case "TGET":
		if len(tokens) < 3 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		t := db.recs[idx].ptr.(*AVLTree)
		if t.Find(tokens[2]) {
			fmt.Println("TRUE")
		} else {
			fmt.Println("FALSE")
		}
	case "TPRINT":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		t := db.recs[idx].ptr.(*AVLTree)
		t.Print()
	// HELP
	case "HELP":
		fmt.Println(
			"МАССИВ (M): MPUSH name val | MINSERT name pos val | MDEL name pos | MSET name pos val | MGET name pos | MPRINT name\n" +
				"ОДНОСВЯЗНЫЙ СПИСОК (F): FPUSH name HEAD/TAIL val | FDEL name HEAD | FDEL name VAL val | FGET name VAL val | FPUSH_AFTER name after val | FPUSH_BEFORE name before val | FDEL_AFTER name after | FDEL_BEFORE name before | FDEL_TAIL name\n" +
				"ДВУСВЯЗНЫЙ СПИСОК (L): LPUSH name HEAD/TAIL val | LDEL name HEAD/TAIL/VAL val | LGET name VAL val | LPUSH_AFTER name after val | LPUSH_BEFORE name before val | LDEL_AFTER name after | LDEL_BEFORE name before\n" +
				"СТЕК (S): SPUSH name val | SPOP name | SPRINT name\n" +
				"ОЧЕРЕДЬ (Q): QPUSH name val | QPOP name | QPRINT name\n" +
				"ДЕРЕВО (T): TINSERT name val | TDEL name val | TGET name val | TPRINT name\n" +
				"HELP — справка\n")
	// PRINT
	case "PRINT":
		if len(tokens) < 2 {
			return
		}
		idx := db.Find(tokens[1])
		if idx == -1 {
			return
		}
		switch db.recs[idx].kind {
		case ARRAY:
			db.recs[idx].ptr.(*MyArray).Print()
		case FLIST:
			db.recs[idx].ptr.(*ForwardList).Print()
		case LLIST:
			db.recs[idx].ptr.(*List).Print()
		case STACK:
			db.recs[idx].ptr.(*Stack).Print()
		case QUEUE:
			db.recs[idx].ptr.(*Queue).Print()
		case AVL:
			db.recs[idx].ptr.(*AVLTree).Print()
		}
	}
}

func split(s string, delim rune) []string {
	var out []string
	for _, token := range strings.Split(s, string(delim)) {
		if token != "" {
			out = append(out, token)
		}
	}
	return out
}

// ---------- MAIN ----------
func main() {
	dbms := NewDBMS()
	scanner := bufio.NewScanner(os.Stdin)
	fmt.Println("Введите команды (конец — пустая строка):")
	for {
		if !scanner.Scan() {
			break
		}
		line := scanner.Text()
		if line == "" {
			break
		}
		dbms.Execute(line)
	}
}
