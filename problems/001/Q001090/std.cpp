#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r;
    cin >> l >> r;
    long long d = (r - l) / 2;
    cout << l + d << ' ' << r - d;
}
