#include <bits/stdc++.h>
using namespace std;
int d[500010];
bool vis[500010];
deque<int> q;
int main()
{
    int b, k;
    cin >> b >> k;
    fill(d, d + k, INT_MAX);
    d[1 % k] = 1;
    q.push_back(1 % k);
    while (!q.empty())
    {
        int x = q.front();
        q.pop_front();
        if (vis[x])
            continue;
        vis[x] = 1;
        int y = 1LL * x * b % k, z = (x + 1) % k;
        if (d[y] > d[x])
        {
            d[y] = d[x];
            q.push_front(y);
        }
        if (d[z] > d[x] + 1)
        {
            d[z] = d[x] + 1;
            q.push_back(z);
        }
    }
    cout << d[0];
}
