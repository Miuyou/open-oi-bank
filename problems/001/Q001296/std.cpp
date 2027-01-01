#include <bits/stdc++.h>
using namespace std;
int main()
{
    int k;
    string s;
    cin >> k >> s;
    size_t l = 0;
    for (int i = 1; i <= k; ++i)
    {
        size_t p = s.find(',', l);
        if (i == k)
        {
            string t = s.substr(l, p - l);
            if (t.empty())
                cout << "EMPTY";
            else
                cout << t;
            return 0;
        }
        if (p == string::npos)
            break;
        l = p + 1;
    }
    cout << "NONE";
}
