#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;
const string STUDENT_NAME = "YOUR FULL NAME";
const string ROLL_NUMBER  = "F24-0659";
const int RR    = 59;
const int T_DIG = RR / 10;
const int U_DIG = RR % 10;
const int M     = 11 + (RR % 5);     
const int START = RR % 7;               
const int DEST  = (RR + 3) % 7;         
const int NV    = 7;
int readInt(const string& p) {
    int x;
    cout << p;
    while (!(cin >> x)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid. " << p; }
    cin.ignore(10000, '\n');
    return x;}
string readLine(const string& p) { cout << p; string s; getline(cin, s); return s; }
void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof d, "%d-%m-%Y", lt);
    strftime(t, sizeof t, "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 4\n"
         << "Student Name : " << STUDENT_NAME << "\n"
         << "Roll Number  : " << ROLL_NUMBER << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";}
// PART 1: HASH TABLES
string hk[10];  
void initKeys() {
    // Key 0 MUST contain your full name. Keys 1-9: replace with real places of YOUR city.
    hk[0] = "Home of " + STUDENT_NAME;
    hk[1] = "Haripur University";
    hk[2] = "DHQ Hospital Haripur";
    hk[3] = "Haripur Bus Stand";
    hk[4] = "Haripur Sabzi Mandi";
    hk[5] = "Government Post Graduate College Haripur";
    hk[6] = "Hattar Industrial Estate";
    hk[7] = "Khanpur Dam";
    hk[8] = "Sarai Saleh Railway Station";
    hk[9] = "Haripur City Park";}
int asciiSum(const string& s) {
    int t = 0;
    for (size_t i = 0; i < s.length(); i++) t += (unsigned char)s[i];
    return t;}
int hashKey(const string& s) { return (asciiSum(s) + RR) % M; }
// ---------- Separate chaining ----------
struct HNode { string key; HNode* next; };
class ChainTable {
    HNode* b[32];
    int cnt, coll;
public:
    ChainTable() { reset(); }
    void reset() { for (int i = 0; i < 32; i++) b[i] = 0; cnt = 0; coll = 0; }
    int count() const { return cnt; }
    int collisions() const { return coll; }
    bool contains(const string& k) const {
        for (HNode* c = b[hashKey(k)]; c; c = c->next) if (c->key == k) return true;
        return false;}
    void insert(const string& k) {
        if (contains(k)) { cout << "  Duplicate key rejected: " << k << "\n"; return; }
        int i = hashKey(k);
        cout << "  Insert \"" << k << "\"  ASCII sum=" << asciiSum(k) << "  h=(" << asciiSum(k) << "+" << RR << ") mod " << M << " = " << i;
        HNode* n = new HNode; n->key = k; n->next = 0;
        if (!b[i]) { b[i] = n; cout << "  -> bucket empty, no collision\n"; }
        else {
            coll++;
            HNode* c = b[i]; while (c->next) c = c->next; c->next = n;
            cout << "  -> COLLISION (bucket already holds \"" << b[i]->key << "\"), appended to chain\n";}
        cnt++;}
    void search(const string& k) const {
        int i = hashKey(k), steps = 0;
        cout << "  Search \"" << k << "\" -> bucket " << i << "\n";
        for (HNode* c = b[i]; c; c = c->next) {
            steps++;
            if (c->key == k) { cout << "  FOUND in bucket " << i << " at chain position " << steps << " (" << steps << " comparison(s))\n"; return; }}
        cout << "  NOT FOUND (" << steps << " comparison(s))\n";}
    bool remove(const string& k) {
        int i = hashKey(k);
        HNode *c = b[i], *p = 0;
        while (c && c->key != k) { p = c; c = c->next; }
        if (!c) { cout << "  Cannot delete: \"" << k << "\" not found\n"; return false; }
        if (p) p->next = c->next; else b[i] = c->next;
        delete c; cnt--;
        cout << "  Deleted \"" << k << "\" from bucket " << i << "\n";
        return true;}
    void display() const {
        cout << "  --- CHAINING HASH TABLE (m=" << M << ") ---\n";
        for (int i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "] ";
            int len = 0;
            for (HNode* c = b[i]; c; c = c->next) { cout << "\"" << c->key << "\" -> "; len++; }
            cout << "NULL";
            if (len > 1) cout << "    <== COLLISION CHAIN (" << len << " keys)";
            cout << "\n"; }}
    void loadFactor() const {
        cout << "  Load Factor = " << cnt << " / " << M << " = " << fixed << setprecision(4) << (double)cnt / M << "\n";
        cout.unsetf(ios::fixed);}};
// ---------- Linear probing ----------
class ProbeTable {
    string slot[32];
    bool used[32];
    int cnt, coll;
public:
    ProbeTable() { reset(); }
    void reset() { for (int i = 0; i < 32; i++) { slot[i] = ""; used[i] = false; } cnt = 0; coll = 0; }
    int collisions() const { return coll; }
    void insert(const string& k) {
        if (cnt >= M) { cout << "  Table full!\n"; return; }
        int h = hashKey(k), i = h, probes = 0;
        cout << "  Insert \"" << k << "\"  h=" << h;
        while (used[i]) {
            coll++; probes++;
            cout << "\n      position " << i << " occupied by \"" << slot[i] << "\" -> COLLISION #" << coll << ", probe next";
            i = (i + 1) % M;}
        slot[i] = k; used[i] = true; cnt++;
        cout << "\n      placed at position " << i << (probes ? "  (displaced from " + to_string(h) + ")" : "  (home position)") << "\n";}
    void display() const {
        cout << "  --- LINEAR PROBING HASH TABLE (m=" << M << ") ---\n";
        for (int i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "] ";
            if (used[i]) {
                cout << "\"" << slot[i] << "\"";
                if (hashKey(slot[i]) != i) cout << "    <== COLLISION: home index was " << hashKey(slot[i]) << ", finally at " << i;
            } else cout << "(empty)";
            cout << "\n";}}};
ChainTable chain;
ProbeTable probe;
void showHashIndexes() {
    cout << "\nHash table size m = 11 + (" << RR << " mod 5) = " << M << "\n"
         << "h(key) = (ASCII sum + " << RR << ") mod " << M << "\n";
    for (int i = 0; i < 10; i++)
        cout << "  " << setw(2) << i + 1 << ". \"" << hk[i] << "\"  ASCII=" << asciiSum(hk[i]) << "  index=" << hashKey(hk[i]) << "\n";}
void partHash() {
    int ch;
    do {
        cout << "\n--- PART 1: HASH TABLES ---\n"
             << "1. Show table size and hash index of all 10 keys\n2. Chaining: insert all 10 keys\n"
             << "3. Chaining: display table\n4. Chaining: search existing key (by number 1-10)\n"
             << "5. Chaining: search a key not in table (typed)\n6. Chaining: delete a key (by number 1-10) & display\n"
             << "7. Chaining: load factor & collision count\n8. Linear probing: insert all 10 keys\n"
             << "9. Linear probing: display table\n10. Compare both methods\n11. Search/delete any typed key (chaining)\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) showHashIndexes();
        else if (ch == 2) { chain.reset(); for (int i = 0; i < 10; i++) chain.insert(hk[i]); }
        else if (ch == 3) chain.display();
        else if (ch == 4) { int n = readInt("Key number (1-10): "); if (n >= 1 && n <= 10) chain.search(hk[n - 1]); }
        else if (ch == 5) chain.search(readLine("Enter a key that is NOT in the table (e.g. Islamabad Airport): "));
        else if (ch == 6) { int n = readInt("Key number (1-10) to delete: "); if (n >= 1 && n <= 10) { chain.remove(hk[n - 1]); chain.display(); chain.loadFactor(); } }
        else if (ch == 7) { chain.loadFactor(); cout << "  Collisions during chaining insertion = " << chain.collisions() << "\n"; }
        else if (ch == 8) { probe.reset(); for (int i = 0; i < 10; i++) probe.insert(hk[i]); cout << "  Total collisions (linear probing) = " << probe.collisions() << "\n"; }
        else if (ch == 9) probe.display();
        else if (ch == 10) {
            cout << "  Collisions with chaining       : " << chain.collisions() << " (run option 2 first)\n"
                 << "  Collisions with linear probing : " << probe.collisions() << " (run option 8 first)\n";
        } else if (ch == 11) {
            string k = readLine("Key: ");
            int w = readInt("1 = search, 2 = delete: ");
            if (w == 1) chain.search(k); else { chain.remove(k); chain.display(); }}} while (ch != 0);}
// PART 2: BINARY SEARCH TREE
struct BNode { int key; BNode *l, *r; };
int bk[10];
BNode* root = 0;
BNode* newB(int k) { BNode* n = new BNode; n->key = k; n->l = n->r = 0; return n; }
BNode* bInsert(BNode* n, int k) {
    if (!n) return newB(k);
    if (k < n->key) n->l = bInsert(n->l, k);
    else if (k > n->key) n->r = bInsert(n->r, k);
    return n;}
BNode* bSearch(BNode* n, int k, int& steps) {
    while (n) { steps++; if (k == n->key) return n; n = (k < n->key) ? n->l : n->r; }
    return 0;}
BNode* bMin(BNode* n) { while (n && n->l) n = n->l; return n; }
BNode* bMax(BNode* n) { while (n && n->r) n = n->r; return n; }
int bHeight(BNode* n) {
    if (!n) return -1;
    int a = bHeight(n->l), b = bHeight(n->r);
    return 1 + (a > b ? a : b);}
BNode* bDelete(BNode* n, int k) {
    if (!n) return 0;
    if (k < n->key) n->l = bDelete(n->l, k);
    else if (k > n->key) n->r = bDelete(n->r, k);
    else {
        if (!n->l) { BNode* t = n->r; delete n; return t; }
        if (!n->r) { BNode* t = n->l; delete n; return t; }
        BNode* s = bMin(n->r);          // inorder successor
        n->key = s->key;
        n->r = bDelete(n->r, s->key);}
    return n;}
void inorder(BNode* n)   { if (n) { inorder(n->l); cout << n->key << " "; inorder(n->r); } }
void preorder(BNode* n)  { if (n) { cout << n->key << " "; preorder(n->l); preorder(n->r); } }
void postorder(BNode* n) { if (n) { postorder(n->l); postorder(n->r); cout << n->key << " "; } }
void printTree(BNode* n, int depth, const string& tag) {
    if (!n) return;
    printTree(n->r, depth + 1, "R");
    cout << "  " << string(depth * 8, ' ') << (depth ? tag + ": " : "ROOT: ") << n->key << "\n";
    printTree(n->l, depth + 1, "L");}
void showTree() {
    if (!root) { cout << "  (tree empty)\n"; return; }
    cout << "  BST structure (rotated: right subtree on top, left at bottom; R:/L: = right/left child):\n";
    printTree(root, 0, "");}
void showTraversals() {
    cout << "  Inorder   : "; inorder(root);   cout << "\n";
    cout << "  Preorder  : "; preorder(root);  cout << "\n";
    cout << "  Postorder : "; postorder(root); cout << "\n";}
void partBST() {
    for (int i = 0; i < 10; i++) bk[i] = (RR + 13 * i) % 100;
    int ch;
    do {
        cout << "\n--- PART 2: BINARY SEARCH TREE ---\n"
             << "1. Display generated keys\n2. Insert all keys (order i=0..9)\n3. Display BST structure\n"
             << "4. Inorder / Preorder / Postorder\n5. Height\n6. Smallest and largest key\n"
             << "7. Search key_5\n8. Delete root (key_0) then display + inorder\n"
             << "9. Search any key\n10. Delete any key\n11. Reset tree\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) {
            cout << "  key_i = (" << RR << " + 13*i) mod 100\n";
            for (int i = 0; i < 10; i++) cout << "  key_" << i << " = (" << RR << " + " << 13 * i << ") mod 100 = " << bk[i] << "\n";
        } else if (ch == 2) { for (int i = 0; i < 10; i++) { root = bInsert(root, bk[i]); cout << "  Inserted " << bk[i] << "\n"; } }
        else if (ch == 3) showTree();
        else if (ch == 4) showTraversals();
        else if (ch == 5) cout << "  Height of BST (edges on longest root-to-leaf path) = " << bHeight(root) << "\n";
        else if (ch == 6) { BNode *a = bMin(root), *b = bMax(root); if (a) cout << "  Smallest = " << a->key << "\n  Largest  = " << b->key << "\n"; else cout << "  Tree empty\n"; }
        else if (ch == 7 || ch == 9) {
            int k = (ch == 7) ? bk[5] : readInt("Key: "), steps = 0;
            BNode* f = bSearch(root, k, steps);
            cout << "  Search " << k << (ch == 7 ? " (key_5)" : "") << ": " << (f ? "FOUND" : "NOT FOUND") << " after " << steps << " comparison(s)\n";
        } else if (ch == 8 || ch == 10) {
            int k = (ch == 8) ? bk[0] : readInt("Key to delete: ");
            cout << "  Deleting " << k << (ch == 8 ? " (root, key_0)" : "") << " (inorder successor rule)\n";
            root = bDelete(root, k);
            showTree(); cout << "  Inorder after deletion: "; inorder(root); cout << "\n";
            cout << "  New height = " << bHeight(root) << "\n";
        } else if (ch == 11) root = 0;
    } while (ch != 0);}
// PART 3: GRAPH (ADJACENCY LIST), BFS, DFS
// Travel mode used for all distances: DRIVING (Google Maps)
string loc[NV] = {
    "Haripur University",
    "DHQ Hospital Haripur",
    "Haripur Bus Stand",
    "Haripur Sabzi Mandi",
    "Government Post Graduate College Haripur",
    "Hattar Industrial Estate",
    "Khanpur Dam"};
struct Edge { int to; double w; Edge* next; };
Edge* adj[NV];
int edgeCount = 0;
bool hasEdge(int u, int v) { for (Edge* e = adj[u]; e; e = e->next) if (e->to == v) return true; return false; }
// neighbours are kept in ALPHABETICAL order of location name
void insertSorted(int u, int v, double w) {
    Edge* n = new Edge; n->to = v; n->w = w; n->next = 0;
    if (!adj[u] || loc[v] < loc[adj[u]->to]) { n->next = adj[u]; adj[u] = n; return; }
    Edge* c = adj[u];
    while (c->next && loc[c->next->to] < loc[v]) c = c->next;
    n->next = c->next; c->next = n;}
bool addRoad(int u, int v, double w) {
    if (u == v) { cout << "  Rejected: self-loop " << u << "\n"; return false; }
    if (w <= 0) { cout << "  Rejected: weight must be positive\n"; return false; }
    if (hasEdge(u, v)) { cout << "  Rejected: duplicate road " << u << "-" << v << "\n"; return false; }
    insertSorted(u, v, w); insertSorted(v, u, w); edgeCount++;
    return true;}
// !!! REPLACE THESE DISTANCES (km) WITH YOUR OWN GOOGLE MAPS DRIVING DISTANCES !!!
void buildGraph() {
    for (int i = 0; i < NV; i++) adj[i] = 0;
    addRoad(0, 1, 6.2);   addRoad(0, 2, 5.0);   addRoad(0, 5, 11.8);
    addRoad(1, 2, 2.1);   addRoad(1, 3, 3.0);   addRoad(1, 4, 2.8);
    addRoad(2, 3, 1.7);   addRoad(2, 5, 9.6);   addRoad(3, 4, 2.2);
    addRoad(4, 6, 14.5);  addRoad(5, 6, 18.3);  addRoad(3, 6, 15.1);}
void showVertices() {
    cout << "  Vertex | Location name\n  -------+-----------------------------\n";
    for (int i = 0; i < NV; i++) cout << "    " << i << "    | " << loc[i] << "\n";}
void showAdj() {
    cout << "  ADJACENCY LIST (neighbours in alphabetical order; weights in km, driving)\n";
    for (int u = 0; u < NV; u++) {
        cout << "  " << u << " (" << loc[u] << "):\n";
        for (Edge* e = adj[u]; e; e = e->next)
            cout << "        -> " << e->to << " (" << loc[e->to] << ")  " << fixed << setprecision(1) << e->w << " km\n"; }
    cout.unsetf(ios::fixed);
  cout << "  Total roads = " << edgeCount << "\n";}
void showRoads() {
    cout << "  ROAD CONNECTIONS (undirected):\n";
    for (int u = 0; u < NV; u++)
        for (Edge* e = adj[u]; e; e = e->next)
            if (u < e->to) cout << "   " << u << " - " << e->to << "  " << loc[u] << "  <->  " << loc[e->to] << "  : " << fixed << setprecision(1) << e->w << " km\n";
    cout.unsetf(ios::fixed);}
int bfsCount(int s, bool show) {
    bool vis[NV]; for (int i = 0; i < NV; i++) vis[i] = false;
    int q[NV], h = 0, t = 0, n = 0;
    vis[s] = true; q[t++] = s;
    while (h < t) {
        int u = q[h++]; n++;
        if (show) cout << "  Visit " << u << " (" << loc[u] << ")\n";
        for (Edge* e = adj[u]; e; e = e->next) if (!vis[e->to]) { vis[e->to] = true; q[t++] = e->to; }}
    return n;}
void dfsRec(int u, bool vis[]) {
    vis[u] = true;
    cout << "  Visit " << u << " (" << loc[u] << ")\n";
    for (Edge* e = adj[u]; e; e = e->next) if (!vis[e->to]) dfsRec(e->to, vis);}
void runDFS(int s) { bool vis[NV]; for (int i = 0; i < NV; i++) vis[i] = false; dfsRec(s, vis); }
void partGraph() {
    int ch;
    do {
        cout << "\n--- PART 3: GRAPH (Adjacency List) ---\n"
             << "1. Display vertices\n2. Display adjacency list\n3. Display road connections list\n"
             << "4. BFS from start vertex " << START << "\n5. DFS from start vertex " << START << "\n"
             << "6. Check connectivity\n7. Add a road (u v km)\n8. BFS/DFS from custom vertex\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) showVertices();
        else if (ch == 2) showAdj();
        else if (ch == 3) showRoads();
        else if (ch == 4) { cout << "  BFS order starting at " << START << " (" << loc[START] << "):\n"; bfsCount(START, true); }
        else if (ch == 5) { cout << "  DFS order starting at " << START << " (" << loc[START] << "):\n"; runDFS(START); }
        else if (ch == 6) cout << "  Vertices reachable from 0: " << bfsCount(0, false) << " of " << NV << (bfsCount(0, false) == NV ? "  -> graph is CONNECTED\n" : "  -> NOT connected\n");
        else if (ch == 7) { int u = readInt("u: "), v = readInt("v: "); int w10 = readInt("distance x10 (e.g. 62 for 6.2 km): "); if (u >= 0 && u < NV && v >= 0 && v < NV) addRoad(u, v, w10 / 10.0); }
        else if (ch == 8) { int s = readInt("Start vertex (0-6): "); if (s >= 0 && s < NV) { cout << " BFS:\n"; bfsCount(s, true); cout << " DFS:\n"; runDFS(s); } }
    } while (ch != 0);}
// PART 4: OWN MIN-HEAP + DIJKSTRA
struct HeapItem { double d; int v; };
class MinHeap {
    HeapItem a[200];
    int n;
    static bool less(const HeapItem& x, const HeapItem& y) { return x.d < y.d || (x.d == y.d && x.v < y.v); }
public:
    MinHeap() : n(0) {}
    bool empty() const { return n == 0; }
    void insert(HeapItem x) {
        int i = n++; a[i] = x;
        while (i > 0 && less(a[i], a[(i - 1) / 2])) { HeapItem t = a[i]; a[i] = a[(i - 1) / 2]; a[(i - 1) / 2] = t; i = (i - 1) / 2; } }
    HeapItem extractMin() {
        HeapItem top = a[0]; a[0] = a[--n];
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, s = i;
            if (l < n && less(a[l], a[s])) s = l;
            if (r < n && less(a[r], a[s])) s = r;
            if (s == i) break;
            HeapItem t = a[i]; a[i] = a[s]; a[s] = t; i = s; }
        return top;}
    void display() const {
        cout << "    Heap array [index: (distance, vertex)] : ";
        if (n == 0) cout << "(empty)";
        for (int i = 0; i < n; i++) cout << i << ":(" << fixed << setprecision(1) << a[i].d << "," << a[i].v << ") ";
        cout.unsetf(ios::fixed);
        cout << "  size=" << n << "\n";}};
int heapOps = 0;
void traceHeap(const string& what, const MinHeap& h) {
    heapOps++;
    if (heapOps <= 5) { cout << "  >> Heap operation #" << heapOps << ": " << what << "\n"; h.display(); }}
void runDijkstra() {
    const double INF = 1e18;
    double dist[NV]; int prev[NV];
    for (int i = 0; i < NV; i++) { dist[i] = INF; prev[i] = -1; }
    MinHeap h; heapOps = 0;
    dist[START] = 0;
    cout << "\nDIJKSTRA from " << START << " (" << loc[START] << "), lazy-insertion min-heap\n";
    h.insert({0, START});
    traceHeap("insert (0.0, " + to_string(START) + ")", h);
    while (!h.empty()) {
        HeapItem t = h.extractMin();
        traceHeap("extractMin -> (" + to_string(t.d).substr(0, to_string(t.d).find('.') + 2) + ", " + to_string(t.v) + ")", h);
        if (t.d > dist[t.v]) { if (heapOps > 5) cout << "  ignore stale entry for vertex " << t.v << "\n"; continue; }
        for (Edge* e = adj[t.v]; e; e = e->next) {
            double nd = t.d + e->w;
            if (nd < dist[e->to]) {
                dist[e->to] = nd; prev[e->to] = t.v;
                h.insert({nd, e->to});
                string s = to_string(nd); s = s.substr(0, s.find('.') + 2);
                traceHeap("insert (" + s + ", " + to_string(e->to) + ")  [relax " + to_string(t.v) + "->" + to_string(e->to) + "]", h); } }}
    cout << "\nSHORTEST DISTANCES from " << START << " (" << loc[START] << "):\n";
    for (int i = 0; i < NV; i++) {
        cout << "  to " << i << " (" << loc[i] << "): ";
        if (dist[i] >= INF) cout << "unreachable\n";
        else cout << fixed << setprecision(1) << dist[i] << " km   predecessor: " << (prev[i] < 0 ? string("-") : to_string(prev[i])) << "\n";}
    cout.unsetf(ios::fixed);
    int path[NV], len = 0;
    for (int v = DEST; v != -1; v = prev[v]) path[len++] = v;
    cout << "\nSHORTEST PATH " << START << " -> " << DEST << " (" << loc[START] << " to " << loc[DEST] << "):\n  ";
    for (int i = len - 1; i >= 0; i--) cout << path[i] << " (" << loc[path[i]] << ")" << (i ? " -> " : "\n");
    cout << "  Total distance = " << fixed << setprecision(1) << dist[DEST] << " km\n";
    cout.unsetf(ios::fixed);
}
// PART 5: TOPOLOGICAL SORT (KAHN) + CYCLE DETECTION
string course[6] = {"Programming Fundamentals", "Object-Oriented Programming", "Data Structures",
                    "Algorithms", "Database Systems", "Software Engineering"};
bool dep[6][6];
void resetDeps() {
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) dep[i][j] = false;
    dep[0][1] = dep[0][2] = true;  
    dep[1][5] = true;             
    dep[2][3] = dep[2][4] = true;   
    dep[3][5] = dep[4][5] = true;   }
void showDeps() {
    cout << "  Courses: "; for (int i = 0; i < 6; i++) cout << i << "=" << course[i] << (i < 5 ? ", " : "\n");
    cout << "  Dependencies (A -> B means A before B):\n";
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) if (dep[i][j]) cout << "   " << course[i] << " -> " << course[j] << "\n";}
bool kahn() {
    int indeg[6] = {0, 0, 0, 0, 0, 0}, q[6], h = 0, t = 0, order[6], cnt = 0;
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) if (dep[i][j]) indeg[j]++;
    cout << "  Indegrees: "; for (int i = 0; i < 6; i++) cout << i << ":" << indeg[i] << " "; cout << "\n";
    cout << "  Zero-indegree vertices (initial queue): ";
    for (int i = 0; i < 6; i++) if (indeg[i] == 0) { q[t++] = i; cout << i << " (" << course[i] << ")  "; }
    cout << "\n";
    while (h < t) {
        int u = q[h++]; order[cnt++] = u;
        cout << "  Process " << u << " (" << course[u] << ")";
        for (int v = 0; v < 6; v++) if (dep[u][v]) {
            indeg[v]--;
            cout << " | indegree[" << v << "] -> " << indeg[v];
            if (indeg[v] == 0) { q[t++] = v; cout << " (enqueue)"; }}
        cout << "\n";}
    cout << "  Processed " << cnt << " of 6 vertices.\n";
    if (cnt < 6) { cout << "  CYCLE DETECTED: processed count < total vertices. No valid topological ordering exists.\n"; return false; }
    cout << "  VALID TOPOLOGICAL ORDER: ";
    for (int i = 0; i < 6; i++) cout << course[order[i]] << (i < 5 ? " -> " : "\n");
    return true;}
void addReverse(int a, int b) {
    if (!dep[a][b]) { cout << "  Edge " << a << "->" << b << " does not exist\n"; return; }
    if (dep[b][a]) { cout << "  Reverse edge already present\n"; return; }
    dep[b][a] = true;
    cout << "  Existing edge: " << course[a] << " -> " << course[b] << "\n"
         << "  Added reverse edge: " << course[b] << " -> " << course[a] << "  (this creates a cycle)\n";}
void partTopo() {
    int ch;
    do {
        cout << "\n--- PART 5: TOPOLOGICAL SORT ---\n"
             << "1. Show dependency graph\n2. Run Kahn's algorithm\n"
             << "3. Add reverse edge (Data Structures->Algorithms reversed) & rerun\n"
             << "4. Reset graph\n5. Run complete demo (steps 1,2,3)\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) showDeps();
        else if (ch == 2) kahn();
        else if (ch == 3) { addReverse(2, 3); kahn(); }
        else if (ch == 4) resetDeps();
        else if (ch == 5) {
            resetDeps(); showDeps();
            cout << "\n[Kahn on acyclic graph]\n"; kahn();
            cout << "\n[Cycle test]\n"; addReverse(2, 3);
            cout << "\n[Kahn after adding reverse edge]\n"; kahn();
        }} while (ch != 0);}
void showParameters() {
    cout << "\n--- PERSONALIZED PARAMETERS ---\n"
         << "Roll Number = " << ROLL_NUMBER << "  ->  RR = " << RR << ", T = " << T_DIG << ", U = " << U_DIG << "\n"
         << "m = 11 + (RR mod 5) = 11 + " << RR % 5 << " = " << M << "\n"
         << "Start = RR mod 7 = " << START << "\n"
         << "Destination = (RR + 3) mod 7 = " << DEST << "\n"
         << "key_i = (RR + 13*i) mod 100, i = 0..9\n";
    for (int i = 0; i < 10; i++) cout << "  key_" << i << " = " << (RR + 13 * i) % 100 << "\n";}
int main() {
    initKeys();
    buildGraph();
    resetDeps();
    printBanner();
    cout << "University/City Information and Navigation System\n";
    int ch;
    do {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Part 1 - Hash Tables (Chaining & Linear Probing)\n2. Part 2 - Binary Search Tree\n"
             << "3. Part 3 - Graph, BFS, DFS\n4. Part 4 - Dijkstra with Min-Heap\n"
             << "5. Part 5 - Topological Sort & Cycle Detection\n6. Show personalized parameters\n0. Exit\n";
        ch = readInt("Choice: ");
        if (ch == 1) partHash();
        else if (ch == 2) partBST();
        else if (ch == 3) partGraph();
        else if (ch == 4) runDijkstra();
        else if (ch == 5) partTopo();
        else if (ch == 6) showParameters();
    } while (ch != 0);
    cout << "Goodbye.\n";
    return 0;
}
