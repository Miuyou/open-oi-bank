#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N];
int main()
{
    int n, k;
    scanf("%d%d", &n, &k);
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
        p[i] = i;
        p[a[j]] = j;
        --k;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
