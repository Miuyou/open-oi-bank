#include <climits>
#include <iostream>
#include <numeric>
using namespace std;

int a[1005];

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int l, r, s;
        cin >> l >> r >> s;
        long long t = s;
        int bad = 0, diff = 0;
        for (int i = l; i < r; ++i)
        {
            t += a[i];
            if (!bad && (t < INT_MIN || t > INT_MAX))
                bad = i;
            if (!diff && (t < 0 || t > USHRT_MAX))
                diff = i;
        }

        long long q = accumulate(a + l, a + r, static_cast<unsigned short>(s));
        long long w = accumulate(a + l, a + r, 0LL + s);
        if (bad)
            cout << bad << " OVERFLOW ";
        else
            cout << "0 " << t << ' ';
        cout << diff << ' ' << q << ' ' << w << '\n';
    }
    return 0;
}
