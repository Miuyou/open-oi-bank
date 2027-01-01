#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
int n, B, a[N];
vector<int> b[N];
void build(int k)
{
    b[k].assign(a + k * B, a + min(n, (k + 1) * B));
    sort(b[k].begin(), b[k].end());
}
int greatercnt(int k, int x)
{
    return b[k].end() - upper_bound(b[k].begin(), b[k].end(), x);
}
int diff(int k, int x)
{
    int smaller = lower_bound(b[k].begin(), b[k].end(), x) - b[k].begin();
    return smaller - greatercnt(k, x);
}
int sign(int x, int y)
{
    return (x > y) - (x < y);
}
int main()
{
    int q;
    cin >> n >> q;
    B = sqrt(n);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int k = 0; k * B < n; ++k)
        build(k);
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        for (int k = 0; k < i / B; ++k)
            ans += greatercnt(k, a[i]);
        for (int j = i / B * B; j < i; ++j)
            ans += a[j] > a[i];
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        l--;
        r--;
        if (l > r)
            swap(l, r);
        int x = a[l], y = a[r];
        ans += sign(y, x);
        for (int k = l / B; k <= r / B; ++k)
        {
            int L = k * B, R = min(n, L + B) - 1;
            if (l < L && R < r)
                ans += diff(k, y) - diff(k, x);
            else
            {
                for (int i = max(l + 1, L); i <= min(r - 1, R); ++i)
                {
                    ans += sign(y, a[i]) - sign(x, a[i]);
                }
            }
        }
        swap(a[l], a[r]);
        build(l / B);
        if (l / B != r / B)
            build(r / B);
        printf("%lld\n", ans);
    }
}
