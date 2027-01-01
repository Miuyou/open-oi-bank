#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, r;
    cin >> l >> r;
    for (int i = l, j = r; i <= j; ++i, --j)
    {
        if (i != l)
            cout << ' ';
        cout << i;
        if (i < j)
            cout << ' ' << j;
    }
}
