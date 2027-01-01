#include <bits/stdc++.h>
using namespace std;
long long a[65];
int main()
{
    long long n;
    cin >> n;
    int h = 0;
    while ((1LL << (h + 1)) <= n)
        h++;
    int cnt = 0;
    for (int i = h; i >= 0; --i)
    {
        if (n >> i & 1)
            cnt++;
        a[i] = cnt * (1LL << i);
    }
    for (int i = 0; i <= h; ++i)
    {
        if (i)
            cout << " ";
        cout << a[i];
    }
}
