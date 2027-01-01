#include <bits/stdc++.h>
using namespace std;
struct range1d
{
    long long l = -400000000, r = 400000000;
    void cut(long long x, long long d)
    {
        l = max(l, x - d);
        r = min(r, x + d);
    }
    long long count(int k)
    {
        long long n = max(0LL, r - l + 1);
        return n / 2 + (n % 2 && abs(l) % 2 == k);
    }
};
int main()
{
    int n;
    cin >> n;
    range1d u, v;
    while (n--)
    {
        int a, b, r;
        scanf("%d%d%d", &a, &b, &r);
        u.cut(a + b, r);
        v.cut(a - b, r);
    }
    cout << u.count(0) * v.count(0) + u.count(1) * v.count(1);
}
