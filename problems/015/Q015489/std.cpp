#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], dep[N], a[N], b[N], sz[N];
using Heap = priority_queue<int, vector<int>, greater<int>>;
Heap h[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        dep[i] = dep[p[i]] + 1;
        sz[i] = 1;
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    int cnt = 0;
    long long cost = 0;
    for (int i = n; i >= 1; --i)
    {
        if (a[i])
            h[i].push(dep[i]);
        if (b[i] && !h[i].empty())
        {
            ++cnt;
            cost += h[i].top() - dep[i];
            h[i].pop();
        }
        if (!p[i])
            break;
        int x = p[i];
        if (sz[i] > sz[x])
            h[i].swap(h[x]);
        while (!h[i].empty())
        {
            h[x].push(h[i].top());
            h[i].pop();
        }
        Heap().swap(h[i]);
        sz[x] += sz[i];
    }
    cout << cnt << " " << cost;
}
