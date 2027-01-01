#include <bits/stdc++.h>
using namespace std;
const int N = 150000 + 10;
vector<int> v[N];
int d[N], mat[N];
queue<int> q;
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        if (a)
        {
            mat[a] = i;
            d[i] = -1;
        }
        else
            q.push(i);
    }
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
        {
            int z = mat[y];
            if (!z)
            {
                cout << d[x];
                return 0;
            }
            if (d[z] != -1)
                continue;
            d[z] = d[x] + 1;
            q.push(z);
        }
    }
    cout << -1;
}
