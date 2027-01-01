#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long f[N];
vector<int> v[N];
bool cmp(int x, int y)
{
    return f[x] < f[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> f[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = n; x >= 1; --x)
    {
        sort(v[x].begin(), v[x].end(), cmp);
        long long sum = 0;
        for (int y : v[x])
        {
            sum += a[y];
            f[x] = min(f[x], f[y] - sum);
        }
    }
    cout << max(-1LL, f[1]);
}
