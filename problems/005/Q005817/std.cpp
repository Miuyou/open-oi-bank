#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k, x;
    cin >> n >> k >> x;
    long long s = 0;
    for (long long t = n; t; t /= k)
        s += t % k;
    puts(s <= x && x <= n && (x - s) % (k - 1) == 0 ? "Yes" : "No");
}
