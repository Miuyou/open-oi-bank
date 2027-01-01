#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, r, x;
    cin >> l >> r >> x;
    if (x - l < r - x)
        cout << "L " << x - l;
    else
        cout << "R " << r - x;
}
