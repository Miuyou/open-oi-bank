#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, last = 0;
    cin >> n;
    int cnt = 0;
    for (long long i = 1, d = 2; i <= n; i += d, ++d)
    {
        ++cnt;
        last = i;
    }
    cout << cnt << ' ' << n - last;
}
