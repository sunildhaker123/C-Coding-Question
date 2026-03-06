#include <bits/stdc++.h>

using namespace std;

// Macros for faster coding
#define ll long long
#define ull unsigned long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vi vector<int>
#define vll vector<ll>
#define vb vector<bool>
#define vs vector<string>
#define vpii vector<pii>
#define vpll vector<pll>
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define rep(i, a, b) for (int i = (a); i < (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define trav(a, x) for (auto &a : x)

// Constants
const int MOD = 1e9 + 7;
// const int INF = 1e9;
// const ll LLINF = 1e18;
// const ld EPS = 1e-9;
// const ld PI = acos(-1.0);

// Fast I/O
void fast_io()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

// Utility functions
ll gcd(ll a, ll b)
{
    return b ? gcd(b, a % b) : a;
}
ll lcm(ll a, ll b)
{
    return a / gcd(a, b) * b;
}
ll power(ll a, ll b, ll mod = MOD)
{
    ll res = 1;
    a %= mod;
    while (b > 0)
    {
        if (b & 1)
            res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

ll mod_inverse(ll a, ll mod = MOD)
{
    return power(a, mod - 2, mod);
}

// Prime checking
bool is_prime(ll n)
{
    if (n <= 1)
        return false;
    if (n <= 3)
        return true;
    if (n % 2 == 0 || n % 3 == 0)
        return false;
    for (ll i = 5; i * i <= n; i += 6)
    {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

// Binary search templates
int lower_bound_custom(vi &arr, int target)
{
    int left = 0, right = sz(arr);
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

// Graph algorithms
class Graph
{
public:
    int n;
    vector<vi> adj;
    vb visited;

    Graph(int nodes) : n(nodes),
                       adj(nodes),
                       visited(nodes, false) {}

    void add_edge(int u, int v)
    {
        adj[u].pb(v);
        adj[v].pb(u);
    }

    void dfs(int u)
    {
        visited[u] = true;
        for (int v : adj[u])
        {
            if (!visited[v])
            {
                dfs(v);
            }
        }
    }

    void bfs(int start)
    {
        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty())
        {
            int u = q.front();
            q.pop();

            for (int v : adj[u])
            {
                if (!visited[v])
                {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }
};

// Disjoint Set Union (Union Find)
class DSU
{
public:
    vi parent,
        rank;

    DSU(int n) : parent(n),
                 rank(n, 0)
    {
        iota(all(parent), 0);
    }

    int find(int x)
    {
        if (parent[x] != x)
        {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y)
    {
        int px = find(x), py = find(y);
        if (px == py)
            return false;

        if (rank[px] < rank[py])
            swap(px, py);
        parent[py] = px;
        if (rank[px] == rank[py])
            rank[px]++;

        return true;
    }

    bool same(int x, int y)
    {
        return find(x) == find(y);
    }
};

// Segment Tree
class SegmentTree
{
public:
    int n;
    vi tree;

    SegmentTree(vi &arr)
    {
        n = sz(arr);
        tree.resize(4 * n);
        build(arr, 1, 0, n - 1);
    }

    void build(vi &arr, int node, int start, int end)
    {
        if (start == end)
        {
            tree[node] = arr[start];
        }
        else
        {
            int mid = (start + end) / 2;
            build(arr, 2 * node, start, mid);
            build(arr, 2 * node + 1, mid + 1, end);
            tree[node] = tree[2 * node] + tree[2 * node + 1];
        }
    }

    void update(int node, int start, int end, int idx, int val)
    {
        if (start == end)
        {
            tree[node] = val;
        }
        else
        {
            int mid = (start + end) / 2;
            if (idx <= mid)
            {
                update(2 * node, start, mid, idx, val);
            }
            else
            {
                update(2 * node + 1, mid + 1, end, idx, val);
            }
            tree[node] = tree[2 * node] + tree[2 * node + 1];
        }
    }

    int query(int node, int start, int end, int l, int r)
    {
        if (r < start || end < l)
            return 0;
        if (l <= start && end <= r)
            return tree[node];

        int mid = (start + end) / 2;
        return query(2 * node, start, mid, l, r) +
               query(2 * node + 1, mid + 1, end, l, r);
    }

    void update(int idx, int val)
    {
        update(1, 0, n - 1, idx, val);
    }

    int query(int l, int r)
    {
        return query(1, 0, n - 1, l, r);
    }
};

template <typename T>
void print_vector(const vector<T> &v)
{
    for (const T &x : v)
        cout << x << " ";
    cout << "\n";
}

template <typename T>
void print_2d(const vector<vector<T>> &v)
{
    for (const auto &row : v)
    {
        for (const T &x : row)
            cout << x << " ";
        cout << "\n";
    }
}

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> segs(m, vector<int>(2));
    rep(i, 0, m)
    {
        cin >> segs[i][0] >> segs[i][1];
    }
    int q;
    cin >> q;
    vector<int> order(q);
    rep(i, 0, q)
    {
        cin >> order[i];
    }
    int ans = -1;
    int l = 1, r = q;
    while (l <= r)
    {
        int mid = l + (r - l) / 2;
        vector<int> change(n, 0);
        rep(i, 0, mid)
        {
            change[order[i] - 1]++;
        }
        vector<int> prefix(n, 0);
        prefix[0] = change[0];
        rep(i, 1, n)
        {
            prefix[i] = prefix[i - 1] + change[i];
        }
        int count = 0;
        for (auto &seg : segs)
        {
            int i = seg[0] - 1, j = seg[1] - 1;
            int ones = prefix[j] - (i > 0 ? prefix[i - 1] : 0);
            if (ones > (j - i + 1) / 2)
            {
                count++;
            }
        }
        if (count > 0)
        {
            ans = mid;
            r = mid - 1;
        }
        else
        {
            l = mid + 1;
        }
    }
    cout << ans << "\n";
}
int main()
{
    fast_io();

    int t = 1;
    cin >> t;

    while (t--)
    {
        solve();
    }

    return 0;
}