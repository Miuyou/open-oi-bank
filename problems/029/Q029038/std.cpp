#include <bits/stdc++.h>
using namespace std;

int main()
{
    int s, t, l, r;
    cin >> s >> t >> l >> r;
    int a = l <= t, b = l <= s;
    cout << t << " " << (t != 0) << " " << (a < r) << "\n";
    cout << s << " " << (s == t) << " " << (b < r) << "\n";
    cout << t << " " << (t != 0) << " " << (l <= t && t < r) << "\n";
    cout << s << " " << (s == t) << " " << (l <= s && s < r) << "\n";
}
