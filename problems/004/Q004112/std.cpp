#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int p[N];
char a[N];
bool ban[N];
void take(int x)
{
    a[x] = '1';
    ban[x] = true;
    for (int y : v[x])
        ban[y] = true;
}
int main()
{
    int n, m;
    cin >> n >> m >> (a + 1);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '0')
            continue;
        if (ban[i])
        {
            cout << "NO";
            return 0;
        }
        take(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!ban[p[i]])
            take(p[i]);
    }
    cout << (a + 1);
}
