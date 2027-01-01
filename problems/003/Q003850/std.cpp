#include <bits/stdc++.h>
using namespace std;
long long sum[300005], ok[300005], score[300005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        long long w, a;
        scanf("%lld%lld", &w, &a);
        sum[i] = sum[i - 1] + w;
        ok[i] = ok[i - 1] + (a >= 0 ? w : 0);
        score[i] = score[i - 1] + w * a;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        --l;
        long long t = sum[r] - sum[l];
        if (!t)
            puts("NA");
        else
            printf("%.12Lf %.12Lf\n", (long double)(ok[r] - ok[l]) / t, (long double)(score[r] - score[l]) / t);
    }
}
