#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
vector<int> v[N];
int d[N];
bool seen[N];
void dfs(int x)
{
    seen[x] = true;
    for (int y : v[x])
        if (!seen[y])
            dfs(y);
}
int main()
{
    int n, m, s = 0;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        char c;
        scanf("%d%d %c", &x, &y, &c);
        if (c == 'R')
            y += n;
        else
            x += n;
        v[x].push_back(y);
        v[y].push_back(x);
        d[x]++;
        d[y]--;
        s = x;
    }
    dfs(s);
    int a = 0, b = 0, cnt = 0;
    for (int i = 1; i <= 2 * n; ++i)
    {
        if (v[i].empty())
            continue;
        if (!seen[i] || abs(d[i]) > 1)
        {
            cout << 0;
            return 0;
        }
        cnt++;
        if (d[i] == 1)
            a++;
        if (d[i] == -1)
            b++;
    }
    if (!a && !b)
        cout << cnt;
    else
        cout << (a == 1 && b == 1);
}
