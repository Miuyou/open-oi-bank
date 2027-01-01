#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, k;
    cin >> q >> k;
    vector<int> a(k);
    while (q--)
    {
        for (int &x : a)
            cin >> x;
        int carry = 0;
        for (int i = 0; i < k; ++i)
        {
            int b, keep = 0;
            cin >> b;
            if (a[i] && b)
            {
                keep = carry;
                carry = min(a[i], b);
            }
            else
            {
                int x = max(a[i], b);
                if (x && carry)
                    carry = min(carry, x);
                else
                {
                    keep = max(carry, x);
                    carry = 0;
                }
            }
            cout << keep << " ";
        }
        cout << carry << "\n";
    }
}
