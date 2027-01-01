#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int p[N], a[N], l[N], r[N];
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    dfs(r[x]);
    printf("%d ", x);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        int x = p[i];
        if (k)
        {
            int y = a[k - 1];
            if (!l[y])
                l[y] = x;
            else
                r[y] = x;
        }
        a[k] = x;
    }
    dfs(p[1]);
}
