#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int inf = 1000000001;
int a[N], b[N];
long long ans;
bool ok = 1;
void dfs(int x, int p)
{
    b[x] = a[x] == -1 ? inf : a[x];
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            b[x] = min(b[x], b[y]);
        }
}
void work(int x, int p, int s)
{
    int k = a[x] == -1 ? (b[x] == inf ? s : b[x]) : a[x];
    if (k < s)
        ok = 0;
    ans += k - s;
    for (int y : v[x])
        if (y != p)
            work(y, x, k);
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    work(1, 0, 0);
    cout << (ok ? ans : -1);
}
