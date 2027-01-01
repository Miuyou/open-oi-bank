#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, cnt = 0;
    cin >> n >> k;
    while (n >= k)
    {
        n -= k;
        ++n;
        ++cnt;
    }
    cout << cnt << ' ' << n;
}
