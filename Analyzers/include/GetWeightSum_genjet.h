#ifndef GetWeightSum_genjet_h
#define GetWeightSum_genjet_h

#include "JHAnalyzerBase.h"

class GetWeightSum_genjet : public JHAnalyzerBase {

public:

  void initializeAnalyzer() override;
  void TruthLoop() override;
  void EventLoop() override;


};



#endif

