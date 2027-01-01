#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, x, last = -1, cnt = 0;
    long long sum = 0;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        int a;
        if (c == 'A')
            a = x++;
        else
            a = ++x;
        sum += a;
        if (last == a)
            ++cnt;
        last = a;
    }
    cout << sum << ' ' << x << ' ' << cnt;
}
