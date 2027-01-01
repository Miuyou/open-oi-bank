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
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    long long sum = area(1, n + 1);
    while (q--)
    {
        int i, j;
        cin >> i >> j;
        if (j < i)
            j += n;
        long long x = area(i, j);
        cout << x << " " << sum - x << "\n";
    }
}
