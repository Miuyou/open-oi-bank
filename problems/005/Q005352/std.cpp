#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int n, q, k, d[N];
vector<int> v[N];
queue<int> b;
int main()
{
    cin >> n >> q >> k;
    for (int i = 0; i < n; ++i)
    {
        v[(i + 1) % n].push_back(i);
        v[i * 2 % n].push_back(i);
    }
    memset(d, -1, sizeof(d));
    d[k] = 0;
    b.push(k);
    while (!b.empty())
    {
        int x = b.front();
        b.pop();
        for (int y : v[x])
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                b.push(y);
            }
    }
    while (q--)
    {
        int x;
        cin >> x;
        printf("%d ", d[x]);
    }
}
