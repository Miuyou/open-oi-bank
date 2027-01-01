#include <bits/stdc++.h>
using namespace std;
long long s[200010];
int main()
{
    int q, l = 0, r = 0;
    cin >> q;
    while (q--)
    {
        int op, x;
        cin >> op;
        if (op == 2)
        {
            ++l;
            continue;
        }
        cin >> x;
        if (op == 1)
        {
            ++r;
            s[r] = s[r - 1] + x;
        }
        else
            cout << s[l + x - 1] - s[l] << " " << s[l + x] - s[l] << "\n";
    }
}
