#include <bits/stdc++.h>
using namespace std;
void answer(long long s, long long t)
{
    if (!t)
    {
        cout << -1;
        return;
    }
    long long d = gcd(s, t);
    cout << s / d << " " << t / d;
}
const int N = 100010, V = 25000;
int a[N];
long long l[N], sum[N];
struct Bit
{
    long long t[V + 1];
    void add(int x, int v)
    {
        for (; x <= V; x += x & -x)
            t[x] += v;
    }
    long long query(int x)
    {
        long long s = 0;
        for (; x; x -= x & -x)
            s += t[x];
        return s;
    }
    void clear()
    {
        fill(t, t + V + 1, 0);
    }
} cnt, val;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        l[i] = cnt.query(a[i] - 1);
        sum[i] = val.query(a[i] - 1);
        cnt.add(a[i], 1);
        val.add(a[i], a[i]);
    }
    cnt.clear();
    val.clear();
    long long s = 0, c = 0;
    for (int i = n; i >= 1; --i)
    {
        long long r = n - i - cnt.query(a[i]);
        long long b = val.query(V) - val.query(a[i]);
        s += a[i] * l[i] * r + b * l[i] - 2 * sum[i] * r;
        c += l[i] * r;
        cnt.add(a[i], 1);
        val.add(a[i], a[i]);
    }
    answer(s, 3 * c);
}
