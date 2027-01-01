#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N];
long long B;
long long dfs(int x)
{
    if (a[x] > B)
        return B + 1;
    long long mx = 0;
    for (auto y : v[x])
        mx = max(mx, dfs(y));
    int k = v[x].size();
    if (k && mx > (B - a[x]) / k)
        return B + 1;
    return a[x] + mx * k;
}
int main()
{
    int n;
    cin >> n >> B;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    long long ans = dfs(1);
    cout << (ans > B ? -1 : ans);
}
