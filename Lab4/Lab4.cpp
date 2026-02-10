#include <iostream>
#include <chrono>
#include <algorithm>
#include <list>
#include <random>
using namespace  std::chrono;
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val = 0) : data(val), prev(nullptr), next(nullptr) {}
};

DNode* tail = nullptr;   // global tail pointer

/*--------------------------------------------------
    Create a doubly linked list with only a head node
--------------------------------------------------*/
DNode* createList() {
    // TODO: Create a head node (dummy node).
    //       Initialize tail to point to the head node.
    //       Return the head pointer.
    return nullptr;

}

/*--------------------------------------------------
    Build the list by inserting n nodes at the tail
--------------------------------------------------*/
void buildList(DNode* head, int n) {
    // TODO: Read n integers.
    //       For each integer, create a new node.
    //       Insert the new node at the end of the list.
    //       Update the global tail pointer.
}

/*--------------------------------------------------
    Insert a new node (value = val) after node p
--------------------------------------------------*/
void insertAfter(DNode* p, int val) {
    // TODO: Create a new node with value val.
    //       Insert it between p and p->next.
    //       If p is the tail, update the tail pointer.
}

/*--------------------------------------------------
    Insert a new node (value = val) before node p
--------------------------------------------------*/
void insertBefore(DNode* p, int val) {
    // TODO: Create a new node with value val.
    //       Insert it between p->prev and p.
    //       Do nothing if p is the head node.
}

/*--------------------------------------------------
    Delete node p (except the head node)
--------------------------------------------------*/
void deleteNode(DNode* p) {
    // TODO: Adjust pointers of p->prev and p->next.
    //       If p is the tail, update the tail pointer.
    //       Free the memory of p.
}

/*--------------------------------------------------
    Traverse the list forward
--------------------------------------------------*/
void forward_traverse(DNode* head) {
    // TODO: Starting from head->next,
    //       print the data of each node until the end.
}

/*--------------------------------------------------
    Traverse the list backward
--------------------------------------------------*/
void reverse_traverse(DNode* head) {
    // TODO: Starting from the tail pointer,
    //       print each node's data until reaching the head.
}

/*--------------------------------------------------
    Delete the entire list (including the head node)
--------------------------------------------------*/
void deleteList(DNode* head) {
    // TODO: Traverse all nodes and delete them one by one.
    //       Finally delete the head node.
    //       Reset tail to nullptr.
}

/*--------------------------------------------------
    Find the k-th node (1-based), skip the head node
--------------------------------------------------*/
DNode* findKth(DNode* head, int k) {
    // TODO: Move through the list starting from head->next.
    //       Return the k-th real node.


    return nullptr;
}
void speedTest() ;
int main() {
    DNode* head = createList();

    cout << "input n and data: " << endl;
    int n;
    cin >> n;

    buildList(head, n);

    cout << "print : ";
    forward_traverse(head);
    reverse_traverse(head);

    int T;
    cin >> T;

    while (T--) {
        string op;
        cin >> op;

        if (op == "IA") {
            int k, x;
            cin >> k >> x;
            DNode* p = findKth(head, k);
            if (p) insertAfter(p, x);
        }
        else if (op == "IB") {
            int k, x;
            cin >> k >> x;
            DNode* p = findKth(head, k);
            if (p) insertBefore(p, x);
        }
        else if (op == "D") {
            int k;
            cin >> k;
            DNode* p = findKth(head, k);
            if (p) deleteNode(p);
        }
    }

    cout << "print : ";
    forward_traverse(head);
    reverse_traverse(head);

    deleteList(head);
    // speedTest();
    return 0;
}

void speedTest() {
    const int N = 100000;   // number of operations
    cout << "\n---- Performance Test (" << N << " operations) ----\n";

    // RNG for random indices
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(1, N);

    /*--------------------------------------------------
        1. Test tail insertion
    --------------------------------------------------*/
    // ----- Custom List -----
    DNode* myHead = createList();

    auto t1 = chrono::high_resolution_clock::now();
    for (int i = 1; i <= N; i++) {
        insertAfter(tail, i);
    }
    auto t2 = chrono::high_resolution_clock::now();
    auto my_insert_tail = chrono::duration<double>(t2 - t1).count();

    // ----- std::list -----
    list<int> stl;

    t1 = chrono::high_resolution_clock::now();
    for (int i = 1; i <= N; i++) {
        stl.push_back(i);
    }
    t2 = chrono::high_resolution_clock::now();
    auto stl_insert_tail = chrono::duration<double>(t2 - t1).count();


    /*--------------------------------------------------
        2. Random insert test
    --------------------------------------------------*/
    t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        int pos = dist(rng);
        DNode* p = findKth(myHead, pos % N + 1);
        insertAfter(p, -1);
    }
    t2 = chrono::high_resolution_clock::now();
    auto my_rand_insert = chrono::duration<double>(t2 - t1).count();

    t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        int pos = dist(rng) % stl.size();
        auto it = stl.begin();
        std::advance(it, pos);
        stl.insert(it, -1);
    }
    t2 = chrono::high_resolution_clock::now();
    auto stl_rand_insert = chrono::duration<double>(t2 - t1).count();


    /*--------------------------------------------------
        3. Random delete test
    --------------------------------------------------*/
    t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        int pos = dist(rng) % N + 1;
        DNode* p = findKth(myHead, pos);
        if (p) deleteNode(p);
    }
    t2 = chrono::high_resolution_clock::now();
    auto my_rand_delete = chrono::duration<double>(t2 - t1).count();

    t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        if (stl.empty()) break;
        int pos = dist(rng) % stl.size();
        auto it = stl.begin();
        std::advance(it, pos);
        stl.erase(it);
    }
    t2 = chrono::high_resolution_clock::now();
    auto stl_rand_delete = chrono::duration<double>(t2 - t1).count();


    /*--------------------------------------------------
        4. Traversal test
    --------------------------------------------------*/
    t1 = chrono::high_resolution_clock::now();
    forward_traverse(myHead);
    t2 = chrono::high_resolution_clock::now();
    auto my_traverse = chrono::duration<double>(t2 - t1).count();

    t1 = chrono::high_resolution_clock::now();
    for (auto x : stl) { (void)x; }
    t2 = chrono::high_resolution_clock::now();
    auto stl_traverse = chrono::duration<double>(t2 - t1).count();


    /*--------------------------------------------------
        Print results
    --------------------------------------------------*/
    cout << "\n--- Results (seconds) ---\n";
    cout << "Custom List - tail insert     : " << my_insert_tail << endl;
    cout << "STD List    - tail insert     : " << stl_insert_tail << endl;

    cout << "Custom List - random insert   : " << my_rand_insert << endl;
    cout << "STD List    - random insert   : " << stl_rand_insert << endl;

    cout << "Custom List - random delete   : " << my_rand_delete << endl;
    cout << "STD List    - random delete   : " << stl_rand_delete << endl;

    cout << "Custom List - traversal       : " << my_traverse << endl;
    cout << "STD List    - traversal       : " << stl_traverse << endl;

    cout << "---------------------------------\n";

    deleteList(myHead);
}
