#pragma GCC optimize("O3,unroll-loops")

/* Author: Aashcharya Gorakh */ 
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace chrono;
using namespace __gnu_pbds;

/*  DEBUGGER  */
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
#define debug(x)
#endif

typedef long double lld;
void _print(long long t) {cerr << t;}
void _print(int t) {cerr << t;}
void _print(string t) {cerr << t;}
void _print(char t) {cerr << t;}
void _print(lld t) {cerr << t;}
void _print(double t) {cerr << t;}
void _print(unsigned long long t) {cerr << t;}

template <class T, class V> void _print(pair <T, V> p);
template <class T> void _print(vector <T> v);
template <class T> void _print(set <T> v);
template <class T, class V> void _print(map <T, V> v);
template <class T> void _print(multiset <T> v);
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(set <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(multiset <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}

/*  PBDS SETUP  */
typedef tree<pair<long long, long long>, null_type, less<pair<long long, long long>>, rb_tree_tag, tree_order_statistics_node_update > pbds; 
void _print(pbds v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}

/*  clang-format off  */
 
/*  TYPES & MACROS  */
#define ll long long 
#define ull unsigned long long
#define pll pair<long long, long long>
#define vll vector<long long>
#define vvll vector<vector<long long>>
#define mll map<long long, long long>
#define umll unordered_map<long long, long long>
#define sll set<long long>
#define sc set<char>
 
#define f(i,s,e) for(long long int i=s;i<e;i++)
#define cf(i,s,e) for(long long int i=s;i<=e;i++)
#define rf(i,e,s) for(long long int i=e-1;i>=s;i--)
#define mp make_pair
#define ff first
#define ss second
#define pb push_back
#define all(x) x.begin(),x.end()

/*  UTILS  */
#define MOD 1000000007 
#define MOD1 998244353 
#define INF 1e18
#define mxe(x) *max_element(x.begin(),x.end())
#define mne(x) *min_element(x.begin(),x.end())
#define sumof(x) accumulate(all(x), 0ll)

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
ll getRandomNumber(ll l, ll r) {return uniform_int_distribution<ll>(l, r)(rng);} 

/*  MATH & NUMBER THEORY  */
ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
ll expo(ll a, ll b, ll mod) {ll res = 1; while (b > 0) {if (b & 1)res = (res * a) % mod; a = (a * a) % mod; b = b >> 1;} return res;}
ll mminvprime(ll a, ll b) {return expo(a, b - 2, b);}
ll mod_add(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a + b) % m) + m) % m;}
ll mod_mul(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a * b) % m) + m) % m;}
ll mod_sub(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a - b) % m) + m) % m;}
ll mod_div(ll a, ll b, ll m) {a = a % m; b = b % m; return (mod_mul(a, mminvprime(b, m), m) + m) % m;}  

/*  Combinatorics  */
struct Combinatorics {
    ll n, p; vll fact, invFact;
    Combinatorics(ll n, ll p) : n(n), p(p) {
        fact.assign(n + 1, 1); invFact.assign(n + 1, 1);
        f(i, 1, n + 1) fact[i] = mod_mul(fact[i - 1], i, p);
        invFact[n] = mminvprime(fact[n], p);
        rf(i, n, 1) invFact[i - 1] = mod_mul(invFact[i], i, p);
    }
    ll nCr(ll n, ll r) {
        if (r < 0 || r > n) return 0;
        return mod_mul(fact[n], mod_mul(invFact[r], invFact[n - r], p), p);
    }
    ll nPr(ll n, ll r) {
        if (r < 0 || r > n) return 0;
        return mod_mul(fact[n], invFact[n - r], p);
    }
};
Combinatorics comb(200005, MOD);

/*  Disjoint Set Union  */
struct DSU {
    vll p, sz;
    DSU(ll n): p(n+1), sz(n+1, 1) {iota(all(p), 0);}
    ll find(ll x) {return p[x] == x ? x : p[x] = find(p[x]);}
    bool unite(ll a, ll b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};

/*  Fenwick Tree  */
struct Fenwick {
    ll n; vll bit;
    Fenwick(ll n) : n(n), bit(n + 1, 0) {}
    void add(ll idx, ll val) { for (; idx <= n; idx += idx & -idx) bit[idx] += val; }
    ll query(ll idx) { ll sum = 0; for (; idx > 0; idx -= idx & -idx) sum += bit[idx]; return sum; }
    ll query(ll l, ll r) { return query(r) - query(l - 1); }
};

/*  Lazy Segment Tree  */
struct LazySegTree {
    ll n; vll tree, lazy; ll NULL_VAL = 0; 
    LazySegTree(ll n) : n(n), tree(4 * n, NULL_VAL), lazy(4 * n, 0) {}
    ll combine(ll a, ll b) { return a + b; } 
    void push(ll node, ll start, ll end) {
        if (lazy[node] == 0) return;
        tree[node] += lazy[node] * (end - start + 1); 
        if (start != end) { lazy[2 * node] += lazy[node]; lazy[2 * node + 1] += lazy[node]; }
        lazy[node] = 0;
    }
    void update(ll node, ll start, ll end, ll l, ll r, ll val) {
        push(node, start, end);
        if (r < start || end < l) return;
        if (l <= start && end <= r) { lazy[node] += val; push(node, start, end); return; }
        ll mid = (start + end) / 2;
        update(2 * node, start, mid, l, r, val); update(2 * node + 1, mid + 1, end, l, r, val);
        tree[node] = combine(tree[2 * node], tree[2 * node + 1]);
    }
    ll query(ll node, ll start, ll end, ll l, ll r) {
        push(node, start, end);
        if (r < start || end < l) return NULL_VAL;
        if (l <= start && end <= r) return tree[node];
        ll mid = (start + end) / 2;
        return combine(query(2 * node, start, mid, l, r), query(2 * node + 1, mid + 1, end, l, r));
    }
};

/*  Main Code  */ 
void solve() {
    ll n; cin >> n;
    vll nums(n);
    f(i,0,n) cin >> nums[i]; 
    
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin); freopen("output.txt", "w", stdout); freopen("error.txt", "w", stderr);
#endif
    auto start1 = high_resolution_clock::now();
    
    ll t; cin >> t;
    while(t--) solve();
    
    auto stop1 = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop1 - start1);
#ifndef ONLINE_JUDGE
    cerr << "\nTime: " << duration.count() / 1000 << " ms" << endl;
#endif
    return 0;
}