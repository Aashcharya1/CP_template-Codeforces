/*
    Author - Aashcharya Gorakh ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
*/ 

#include <bits/stdc++.h>
using namespace std;

/* clang-format off */

/* TYPES  */
#define ll long long
#define ull unsigned long long
#define pll pair<long long, long long>
#define vll vector<long long>
#define vvll vector<vector<long long>>
#define mll map<long long, long long>
#define umll unordered_map<long long, long long>
#define sll set<long long>
#define sc set<char>

/* FUNCTIONS */
#define f(i,s,e) for(long long int i=s;i<e;i++)
#define cf(i,s,e) for(long long int i=s;i<=e;i++)
#define rf(i,e,s) for(long long int i=e-1;i>=s;i--)
#define af(it,mpp) for(auto it = mpp.begin(); it != mpp.end(); ++it)
#define mp make_pair
#define ff first
#define ss second
#define pb push_back
#define e cout << endl

/* PRINTS */
template <class T>
void print_v(vector<T> &v) { for (auto x : v) cout << x << " "; cout << endl; }

/* UTILS */
#define MOD 1e9 + 7 
#define PI 3.1415926535897932384626433832795
#define INF 1e18
#define read(type) readInt<type>()
#define all(x) x.begin(),x.end()
#define mxe(x) *max_element(x.begin(),x.end())
#define mne(x) *min_element(x.begin(),x.end())
#define sumof(x) accumulate(all(x), 0ll)
ll min(ll a,ll b) { if (a<b) return a; return b; }
ll max(ll a,ll b) { if (a>b) return a; return b; }
ll gcd(ll a,ll b) { if (b==0) return a; return gcd(b, a%b); }
ll lcm(ll a,ll b) { return a/gcd(a,b)*b; }
ll euclidean_dist(ll x1, ll y1, ll x2, ll y2){return (x1 - x2)*(x1 - x2) + (y1 - y2)*(y1 - y2); }
void swap(ll &a, ll &b){ ll x = a; a = b; b = x; }
string to_upper(string a) { for (int i=0;i<(int)a.size();++i) if (a[i]>='a' && a[i]<='z') a[i]-='a'-'A'; return a; }
string to_lower(string a) { for (int i=0;i<(int)a.size();++i) if (a[i]>='A' && a[i]<='Z') a[i]+='a'-'A'; return a; }
bool prime(ll a) { if (a==1) return 0; for (int i=2;i<=round(sqrt(a));++i) if (a%i==0) return 0; return 1; }
void yes() { cout<<"YES"<<endl; }
void no() { cout<<"NO"<<endl; }

/* All Required define Pre-Processors and typedef Constants */
typedef long int int32;
typedef unsigned long int uint32;
typedef long long int int64;
typedef unsigned long long int  uint64;

/* Disjoint Set */
struct DSU {
    vll p;
    DSU(ll n): p(n+1) {
        iota(all(p), 0);
    }
    ll find(ll x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    bool unite(ll a, ll b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        p[b] = a;
        return true;
    }
};

/* Main Code */
void solve() {
    ll h, d; cin >> h >> d; 
    map<pll>, ll> min_turns;
    priority_queue<array<ll, 4>, vector<array<ll, 4>>, greater<array<ll, 4>>> pq;

    pq.push({0, 0, 0, h});
    min_turns[{0, 0}] = 0;

    while (!pq.empty()) {
        array<ll, 4> current = pq.top();
        pq.pop();
        ll turns = current[0];
        ll pos = current[1];
        ll cons_moves = current[2];
        ll health = current[3];
        if (turns > min_turns.at({pos, cons_moves})) continue;
        if (pos == d) {
            cout << turns; e;
            return;
        }
        ll next_pos = pos + 1;
        if (next_pos <= d) {
            ll next_cons_moves = cons_moves + 1;
            ll move_cost = next_cons_moves;

            if (health > move_cost) {
                ll new_health = health - move_cost;
                ll new_turns = turns + 1;
                pll next_state_key = {next_pos, next_cons_moves};
                if (min_turns.find(next_state_key) == min_turns.end() || new_turns < min_turns[next_state_key]) {
                    min_turns[next_state_key] = new_turns;
                    pq.push({new_turns, next_pos, next_cons_moves, new_health});
                }
            }
        }

        if (next_pos <= d) {
            ll health_after_rest = health + 1;
            ll move_cost_after_rest = 1;
            if (health_after_rest > move_cost_after_rest) {
                 ll new_health = health_after_rest - move_cost_after_rest;
                 ll new_turns = turns + 2; 
                 ll next_cons_moves_after_rest = 1;
                 pll next_state_key = {next_pos, next_cons_moves_after_rest};

                 if (min_turns.find(next_state_key) == min_turns.end() || new_turns < min_turns[next_state_key]) {
                    min_turns[next_state_key] = new_turns;
                    pq.push({new_turns, next_pos, next_cons_moves_after_rest, new_health});
                 }
            }
        }
    }
}
    

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    ll t; cin >> t;
    while(t--) solve();
}