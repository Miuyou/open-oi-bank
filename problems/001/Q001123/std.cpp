#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, a, x, b, y;
    cin >> l >> a >> x >> b >> y;
    int first = a ? l - x : x;
    int last = b ? l - y : y;
    cout << last - first;
}
