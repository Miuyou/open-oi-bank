#include <bits/stdc++.h>
using namespace std;
int state[200005];

int main()
{
    int n;
    string a;
    cin >> n >> a;
    int miss = 0, safe = 0, risk = 0;
    for (int i = 1; i <= n; ++i)
    {
        int k, mask = i == 1 ? 1 : 0;
        cin >> k;
        while (k--)
        {
            int p;
            cin >> p;
            mask |= state[p];
        }
        char t = a[i - 1];
        int bit = t == 'I' || t == 'i' ? 2 : 4;
        if (t == 'I' || t == 'C')
        {
            if (mask)
                mask = bit;
        }
        else if (!mask)
            ++miss;
        else if (mask == bit)
            ++safe;
        else
            ++risk;
        state[i] = mask;
    }
    cout << miss << ' ' << safe << ' ' << risk;
}
