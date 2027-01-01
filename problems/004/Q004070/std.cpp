#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], cnt[N];
int main()
{
    int n;
    cin >> n;
    int ans = n;
    for (int i = 1; i <= n - 2; ++i)
    {
        scanf("%d", &a[i]);
        if (!cnt[a[i]]++)
            --ans;
    }
    printf("%d", ans);
    for (int i = 1; i <= n - 2; ++i)
    {
        --ans;
        if (--cnt[a[i]] == 0)
            ++ans;
        printf(" %d", ans);
    }
}
