#include <bits/stdc++.h>
using namespace std;
long long k, b;
long long get(long long n)
{
    if (n < 0)
        return 0;
    if (n % 4 == 0)
        return n;
    if (n % 4 == 1)
        return 1;
    if (n % 4 == 2)
        return n + 1;
    return 0;
}
long long work(long long n)
{
    if (n < b)
        return get(n);
    long long t = (n - b) >> k;
    return get(n) ^ (get(t) << k) ^ (t % 2 ? 0 : b);
}
int main()
{
    long long l, r;
    cin >> l >> r >> k >> b;
    cout << (work(r) ^ work(l - 1));
}
