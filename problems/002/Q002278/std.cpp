#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
map<long long, int> f;
int dfs(long long x)
{
    if (x <= 1)
        return x;
    if (f.count(x))
        return f[x];
    return f[x] = (dfs(x / 2) + dfs(x / 3)) % mod;
}
int main()
{
    long long n;
    cin >> n;
    cout << dfs(n);
}
