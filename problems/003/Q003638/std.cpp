#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
int deg[N];
vector<int> v[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        deg[x]++;
        deg[y]++;
    }
    if (k == 1)
    {
        cout << 0;
        return 0;
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 1)
            q.push(i);
    int s = n;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        s--;
        for (int y : v[x])
        {
            if (deg[y] && --deg[y] == 1)
                q.push(y);
        }
    }
    long long a = k, b = 0;
    for (int i = 2; i <= s; ++i)
    {
        long long c = (a * (k - 1) + b * (k - 2)) % mod;
        a = b;
        b = c;
    }
    for (int i = s + 1; i <= n; ++i)
        b = b * (k - 1) % mod;
    cout << b;
}
