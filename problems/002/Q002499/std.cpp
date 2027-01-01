#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, id = 0;
    long long u = 0, v = 0, sum = 0, best = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (!a[i])
            ++v;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!a[i])
        {
            sum += u + 1;
            --v;
        }
        else
        {
            ++u;
            if (u * v - a[i] > best)
            {
                best = u * v - a[i];
                id = i;
            }
        }
    }
    printf("%lld %d\n", sum - best, id);
}
