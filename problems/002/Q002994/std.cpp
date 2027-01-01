#include <bits/stdc++.h>
using namespace std;
int phi(int n)
{
    int ans = n;
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        ans -= ans / i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    vector<int> d;
    for (int i = 1; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        d.push_back(i);
        if (i != n / i)
            d.push_back(n / i);
    }
    sort(d.begin(), d.end());
    int t = d.size();
    vector<int> sum(t + 1);
    for (int i = 0; i < t; ++i)
        sum[i + 1] = sum[i] + phi(n / d[i]);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int a = lower_bound(d.begin(), d.end(), l) - d.begin();
        int b = upper_bound(d.begin(), d.end(), r) - d.begin();
        printf("%d\n", sum[b] - sum[a]);
    }
}
