#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
int d[N], t[N], s[N];
queue<int> a;
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i] = v[i].size();
        if (d[i] <= 1)
        {
            t[i] = 1;
            a.push(i);
        }
    }
    while (!a.empty())
    {
        int x = a.front();
        a.pop();
        ++s[t[x]];
        for (int y : v[x])
            if (!t[y] && --d[y] == 1)
            {
                t[y] = t[x] + 1;
                a.push(y);
            }
    }
    for (int i = 1; i <= n; ++i)
        s[i] += s[i - 1];
    while (q--)
    {
        int k;
        cin >> k;
        cout << n - s[min(k, n)] << '\n';
    }
}
