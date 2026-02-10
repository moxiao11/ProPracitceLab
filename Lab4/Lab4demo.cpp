#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

// 创建头结点
Node* createList() {
    Node* head = new Node(); // 带头结点
    head->next = nullptr;
    return head;
}

// 尾插法建立链表
void buildListTail(Node* head, int n) {
    Node* tail = head;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        Node* newNode = new Node(val);
        tail->next = newNode;
        tail = newNode;
    }
    tail->next = nullptr;
}

// 删除指定值的节点
void deleteNode(Node* head, int val) {
    Node* p = head;
    while (p->next && p->next->data != val)
        p = p->next;
    if (p->next) {
        Node* tmp = p->next;
        p->next = tmp->next;
        delete tmp;
    }
}

// 遍历输出
void printList(Node* head) {
    Node* p = head->next;
    while (p) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

int main() {
    Node* head = createList();  // 创建带头结点链表
    cout << "input n and data: " << endl; // 输入n和n个数据
    int n;
    cin >> n;
    buildListTail(head, n);

    cout << "print : ";
    printList(head);

    deleteNode(head, 3);
    cout << "delete number 3 and then print:";
    printList(head);

    return 0;
}
