#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> a;
map<int, int> f;
void gen(long long x)
{
    if (x > n)
        return;
    if (x > 1 && n % x == 0)
        a.push_back(x);
    gen(x * 10);
    gen(x * 10 + 1);
}
int dfs(int x)
{
    if (x == 1)
        return 0;
    if (f.count(x))
        return f[x];
    int ans = 100;
    for (int y : a)
        if (x % y == 0)
            ans = min(ans, dfs(x / y) + 1);
    return f[x] = ans;
}
int main()
{
    cin >> n;
    gen(1);
    int ans = dfs(n);
    cout << (ans >= 100 ? -1 : ans);
}
