#include <bits/stdc++.h>
using namespace std;
long long countP(long long n, int p)
{
    long long ans = 0;
    while (n)
    {
        n /= p;
        ans += n;
    }
    return ans;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r;
        int p;
        scanf("%lld%lld%d", &l, &r, &p);
        printf("%lld\n", countP(r, p) - countP(l - 1, p));
    }
}
