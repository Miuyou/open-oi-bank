#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, d;
    cin >> l >> r >> d;
    if (!d)
        cout << (l == 0);
    else
        cout << (r + 9 - d) / 9 - (l ? (l + 8 - d) / 9 : 0);
}
