#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], p;
int mat[N];
int get(int x, int ban)
{
    for (int y : v[x])
    {
        if (!mat[y] && y != ban)
            return y;
    }
    return 0;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        if (!mat[x] && !mat[y])
        {
            mat[x] = y;
            mat[y] = x;
            p.push_back(x);
        }
    }
    for (int x : p)
    {
        int y = mat[x], a = get(x, 0), b = get(y, 0);
        if (!a || !b)
            continue;
        if (a == b)
        {
            b = get(y, a);
            if (!b)
            {
                b = a;
                a = get(x, b);
                if (!a)
                    continue;
            }
        }
        mat[x] = a;
        mat[a] = x;
        mat[y] = b;
        mat[b] = y;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", mat[i]);
}
