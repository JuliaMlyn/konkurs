//Konkurs Adepci IT – płatne praktyki – Julia Młynarczyk

#include <iostream>
#include <string>
#include <regex>
#include <sstream>
#include "FastText_files/fasttext.h"

using namespace std;
using namespace fasttext;

int main()
{
    const string text = "epomj ezno yudndve. nuopxuiv diozgdbzixev rkgtrv iv ivnuv xjyudziijnx.vwt fjiotipjrvx rturvidz, rtngde fjy uvyvidv iv:epomj.ezno.yudndve@vyzkxd.do";
    string changed = text;
    char* sign = changed.data();
    
    string bestVersion = "";
    float maxProbability = -1.0;

    //model initcialization
    FastText ft;
    string modelPath = "lid.176.bin";
    ft.loadModel(modelPath);

    vector <pair <real, string>> predictions;

    for (int i = 1; i < 26; ++i){
        sign = changed.data(); 
        
        for (int j = 0; j < text.length(); ++j){
            if (*sign >= 65 && *sign <= 90 || *sign >= 97 && *sign <= 122){
                if (*sign == 90) *sign = 65;  
                else if (*sign == 122) *sign = 97;    
                else *sign += 1; 
            }
            sign++;
        }
      
        stringstream ss(changed);
        ft.predictLine(ss, predictions, 1, 0.0);

        for (auto& pred : predictions) {
            if (pred.second == "__label__pl" && pred.first > 0.6) {
                if (predictions[0].first > maxProbability) {
                    maxProbability = predictions[0].first;
                    bestVersion = changed;
                }
            }
        }
        predictions.clear();

        cout << changed << endl << endl;
    }

    cout << "Wiadomosc: " << bestVersion << endl;

    // the e-mail extraction - REGEX
    regex email_pattern(R"([\w.%+-]+@[\w.-]+\.[a-z]{2,})", regex_constants::icase);

    for (sregex_iterator i(bestVersion.begin(), bestVersion.end(), email_pattern), end; i != end; ++i){
        cout << "Wyodrebniony e-mail: " << i->str() << endl;
    }

    return 0;
}
