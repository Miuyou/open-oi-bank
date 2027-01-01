#include <bits/stdc++.h>
using namespace std;
int a[1000010], cnt[2010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        a[i] += 1000;
        cnt[a[i] + 1]++;
    }
    for (int i = 1; i <= 2000; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            printf(" ");
        printf("%d", ++cnt[a[i]]);
    }
}
