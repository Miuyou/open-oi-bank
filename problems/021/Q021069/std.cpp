#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
string s;
long long ans;
struct node
{
    int a, b, c;
    long long ab, bc;
};
node solve(int l, int r)
{
    if (l == r)
        return {s[l] == 'A', s[l] == 'B', s[l] == 'C', 0, 0};
    int mid = (l + r) / 2;
    node x = solve(l, mid), y = solve(mid + 1, r);
    long long t = (x.ab * y.c + x.a * y.bc) % mod;
    ans = (ans + t * (r - l + 1)) % mod;
    long long ab = (x.ab + y.ab + 1LL * x.a * y.b) % mod;
    long long bc = (x.bc + y.bc + 1LL * x.b * y.c) % mod;
    return {x.a + y.a, x.b + y.b, x.c + y.c, ab, bc};
}
int main()
{
    int n;
    cin >> n >> s;
    solve(0, n - 1);
    cout << ans << "\n";
}
