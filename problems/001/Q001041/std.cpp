#include <bits/stdc++.h>
using namespace std;
int main()
{
    int year[] = {1984, 1989, 1995, 2007, 2019};
    int cnt[] = {1, 2, 2, 1, 1};
    int l, r, a = 0, b = 0;
    cin >> l >> r;
    for (int i = 0; i < 5; ++i)
        if (l <= year[i] && year[i] <= r)
        {
            a += cnt[i];
            ++b;
        }
    cout << a << ' ' << b;
}
