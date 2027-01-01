#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
struct point
{
    long long x, y;
} p[N];
long long s[N];
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
long long area(int i, int j)
{
    return abs(s[j] - s[i] + cross(p[j], p[i]));
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].x >> p[i].y;
        p[i + n] = p[i];
    }
    for (int i = 1; i < 2 * n; ++i)
        s[i + 1] = s[i] + cross(p[i], p[i + 1]);
}
long long best = LLONG_MAX, cnt;
void update(long long d, int c)
{
    if (d < best)
    {
        best = d;
        cnt = c;
    }
    else if (d == best)
        cnt += c;
}
int main()
{
    int n;
    long long a, b;
    cin >> n >> a >> b;
    init(n);
    long long target = a * area(1, n + 1), k = a + b;
    for (int i = 1; i <= n; ++i)
    {
        int L = i + 2, R = i + n - 2, l = L, r = R + 1;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (k * area(i, mid) >= target)
                r = mid;
            else
                l = mid + 1;
        }
        int j = l;
        if (j > L)
        {
            long long v = area(i, j - 1);
            l = L;
            r = j - 1;
            while (l < r)
            {
                int mid = (l + r) / 2;
                if (area(i, mid) >= v)
                    r = mid;
                else
                    l = mid + 1;
            }
            update(target - k * v, j - l);
        }
        if (j <= R)
        {
            long long v = area(i, j);
            l = j;
            r = R + 1;
            while (l < r)
            {
                int mid = (l + r) / 2;
                if (area(i, mid) > v)
                    r = mid;
                else
                    l = mid + 1;
            }
            update(k * v - target, l - j);
        }
    }
    cout << best << " " << cnt;
}
