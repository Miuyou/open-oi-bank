#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int d[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    int cnt = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        cnt++;
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    cout << (cnt == n ? 1 : 2);
}
