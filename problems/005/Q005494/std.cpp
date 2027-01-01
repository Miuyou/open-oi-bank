#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k;
    cin >> n >> k;
    long long t = n - 1;
    cout << 2 * (t / k) + min(2LL, t % k) << ' ' << n - k + 1;
}
