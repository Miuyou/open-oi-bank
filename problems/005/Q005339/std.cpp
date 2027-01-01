#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int main()
{
    cin >> n >> m;
    read();
    if (m != n - 1)
    {
        puts("NO");
        return 0;
    }
    int x = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (v[i].empty() || v[i].size() > 2)
        {
            puts("NO");
            return 0;
        }
        if (v[i].size() == 1 && !x)
            x = i;
    }
    int start = x, fa = 0, t = 0;
    while (x)
    {
        int z = 0;
        for (int y : v[x])
            if (y != fa)
                z = y;
        fa = x;
        x = z;
        t++;
    }
    if (t < n)
        puts("NO");
    else
        cout << start << " " << fa;
}
