#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long w, v;
    int id;
} a[N];

bool cmp(const node &x, const node &y)
{
    return x.v * y.w > y.v * x.w;
}

int main()
{
    int n, k;
    long long c;
    cin >> n >> c >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].w >> a[i].v;
        a[i].id = i;
    }
    sort(a + 1, a + n + 1, cmp);
    long long p = 0, q = 1, l = 0, r = 0;
    for (int i = 1; i <= n;)
    {
        int j = i;
        long long w = 0, v = 0, b = 0;
        while (j <= n && a[i].v * a[j].w == a[j].v * a[i].w)
        {
            w += a[j].w;
            v += a[j].v;
            if (a[j].id == k)
                b = a[j].w;
            ++j;
        }
        long long t = min(c, w);
        if (b)
        {
            l = max(0LL, t - (w - b));
            r = min(t, b);
        }
        if (t < w)
        {
            p = p * a[i].w + t * a[i].v;
            q = a[i].w;
            break;
        }
        p += v;
        c -= t;
        i = j;
    }
    long long g = gcd(p, q);
    cout << p / g << " " << q / g << " " << l << " " << r << "\n";
}
