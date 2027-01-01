#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], p[N], que[N], a[N], b[N];
void print(int x, int y)
{
    int k = 0;
    while (x != y)
    {
        a[++k] = x;
        b[k] = y;
        x = p[x];
        y = p[y];
    }
    printf("%d\n", 2 * k + 1);
    for (int i = 1; i <= k; ++i)
        printf("%d ", a[i]);
    printf("%d", x);
    for (int i = k; i; --i)
        printf(" %d", b[i]);
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i])
            continue;
        int l = 0, r = 1;
        que[0] = i;
        d[i] = 1;
        while (l < r)
        {
            int x = que[l++];
            for (auto y : v[x])
            {
                if (!d[y])
                {
                    d[y] = d[x] + 1;
                    p[y] = x;
                    que[r++] = y;
                }
                else if (d[y] == d[x])
                {
                    print(x, y);
                    return 0;
                }
            }
        }
    }
    cout << 0;
}
