#include <bits/stdc++.h>
using namespace std;
int a[500010], p[500010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        p[a[i]] = i;
    }
    for (int i = 1; i <= n && k; ++i)
    {
        if (a[i] == i)
            continue;
        int j = p[i];
        swap(a[i], a[j]);
        p[a[i]] = i;
        p[a[j]] = j;
        --k;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
