#include <bits/stdc++.h>
using namespace std;
long long a, b, k;
long long get(long long n)
{
    return n - n / k * b - min(b, n % k);
}
int main()
{
    int q;
    cin >> a >> b >> q;
    if (a > b)
        swap(a, b);
    k = lcm(a, b);
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        cout << get(r + 1) - get(l) << '\n';
    }
}
