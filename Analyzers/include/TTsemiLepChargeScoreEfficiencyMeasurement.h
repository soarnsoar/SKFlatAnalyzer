#ifndef TTsemiLepChargeScoreEfficiencyMeasurement_h
#define TTsemiLepChargeScoreEfficiencyMeasurement_h

#include "JHAnalyzerBase.h"

class TTsemiLepChargeScoreEfficiencyMeasurement : public JHAnalyzerBase {

public:

  void initializeAnalyzer() override;
  void EventLoop() override;
  void TruthLoop() override;
  void RunLHEinfo();
  void RunGENinfo();


  bool CheckIsMuonChannel();
  bool CheckIsElectronChannel();
  void SetIsMuonChannel();
  void SetIsElectronChannel();
  
  void SetMuon(const Muon& _l1);
  void SetElectron(const Electron& _l1);
  
  void RunReco();


  void Run();


  void RunBJet(TString bjetname, int bjetidx, int bgenidx, TLorentzVector& Tcand);
  
  




  void FillHistOtherObject(TString cutname);

  void FillHistBJet(TString cutname, int bjetidx, int bgenidx, TLorentzVector &Tcand);
  TString GetCutSuffix_OLD(double this_bjet_pt, double this_bjet_eta,bool ignore_etabin=false);
  TString GetCutSuffix_Pt(const Jet& _this_jet);
  TString GetCutSuffix_mOverPt(const Jet& _this_jet);
  TString cut_suffix, cut_suffix_Pt, cut_suffix_mOverPt;

  TString cut_suffix_muH,cut_suffix_muL,cut_suffix_eH,cut_suffix_eL;
  TString cut_suffix_jH;
  /*vector<double> v_cut_muH_PT30To50, v_cut_muH_PT50To70,v_cut_muH_PT70To100,v_cut_muH_PT100To140,v_cut_muH_PT140ToInf;
  vector<double> v_cut_muL_PT30To50, v_cut_muL_PT50To70,v_cut_muL_PT70To100,v_cut_muL_PT100To140,v_cut_muL_PT140ToInf;
  vector<double> v_cut_eH_PT30To50, v_cut_eH_PT50To70,v_cut_eH_PT70To100,v_cut_eH_PT100To140,v_cut_eH_PT140ToInf;
  vector<double> v_cut_eL_PT30To50, v_cut_eL_PT50To70,v_cut_eL_PT70To100,v_cut_eL_PT100To140,v_cut_eL_PT140ToInf;


  vector<TString> str_v_cut_muH_PT30To50, str_v_cut_muH_PT50To70,str_v_cut_muH_PT70To100,str_v_cut_muH_PT100To140,str_v_cut_muH_PT140ToInf;
  vector<TString> str_v_cut_muL_PT30To50, str_v_cut_muL_PT50To70,str_v_cut_muL_PT70To100,str_v_cut_muL_PT100To140,str_v_cut_muL_PT140ToInf;
  vector<TString> str_v_cut_eH_PT30To50, str_v_cut_eH_PT50To70,str_v_cut_eH_PT70To100,str_v_cut_eH_PT100To140,str_v_cut_eH_PT140ToInf;
  vector<TString> str_v_cut_eL_PT30To50, str_v_cut_eL_PT50To70,str_v_cut_eL_PT70To100,str_v_cut_eL_PT100To140,str_v_cut_eL_PT140ToInf;  
  */

  
  TString GetCutSuffix_muH(const Jet& _this_jet);
  TString GetCutSuffix_muL(const Jet& _this_jet);
  TString GetCutSuffix_eH(const Jet& _this_jet);
  TString GetCutSuffix_eL(const Jet& _this_jet);

  TString GetCutSuffix_jH(const Jet& _this_jet);
  
  
  
  void SetTopAndW();
  TString LepCh, LepSign;


  bool IsMuonChannel;
  bool IsElectronChannel;

  //For truth level into
  bool IsTauChannel_LHE;
  bool IsMuonChannel_LHE;
  bool IsElectronChannel_LHE;
  int bLepCharge_LHE;
  int bLep_True_genidx;
  int bLep_True_PID;

  int bHadCharge_LHE;
  int bHad_True_genidx;
  int bHad_True_PID;


  int Whad_q1_pid, Whad_q2_pid;
  vector<int> v_idx_lightquark_GEN;
  int idx_bquark_GEN, idx_bbarquark_GEN;
  int i_lepton_GEN,i_neutrino_GEN;
  void SetEventWeight();
  
  bool HasMatchedRecoJet(int genidx, double dRcut=0.4);
  bool HasFlavourMatchedRecoJet(int genidx);


  Lepton mu1;
  Lepton el1;
  TLorentzVector vtW;
  Lepton l1;
  unsigned int njet, nbjet;
  vector<Lepton> v_tightlep;
  vector<int> v_tightmuonidx;
  vector<int> v_tightelectronidx;

  vector<int> v_jetidx;
  vector<int> v_bjetidx;

  vector<Jet> v_tightjet;
  vector<Jet> v_bjet;

  TTsemiLepChargeScoreEfficiencyMeasurement();
  ~TTsemiLepChargeScoreEfficiencyMeasurement();

  //flags
  bool noveto;
  bool HcbCR;
  bool newlepveto;
  //bool jetlepveto;
  //TString jetidtight;
  //bool TopMassWindow;
  bool chi2kincut;
  //bool ApplyBtagSF;
  bool splitcharge;
  bool noetabin;
  bool HighJetOnly;
  bool RunBasicObjectOnly;
  bool NoJetVeto;
  bool use_dasym;
  //bool FlavourMatchBase;
  bool ForBinning;
  bool LeptonPt50;
  bool njet4;
  bool MuonChargeOnly;
  bool ElectronChargeOnly;
  bool JetChargeOnly;
  bool simplecat;
  bool ForMeasure;
  bool apply_bchargeideff;
  bool apply_sltideff;
  bool apply_bchargeeff_TT;
  //
  bool jcorrelstudy;
  TString JETPUID="";
  //bool TurnOnFillHist;

  int i_LightJet1,i_LightJet2;
  int iblep;
  int ibhad;
  int iq1;
  int iq2;
  double vz_fit;

  TLorentzVector Tlep_cand,Thad_cand,Wlep_cand,Whad_cand,neutrino_cand;
  
  //pair<int,bool> bLepCand_Charge,bHadCand_Charge;
  //tuple<int,bool,int> bLepCand_Charge_info,bHadCand_Charge_info;
  //int bLepCand_Charge,bHadCand_Charge;
  //bool bLepCand_NotUseOppositeCharge,bHadCand_NotUseOppositeCharge;
  //int bLepCand_iLep, bHadCand_iLep;

  int bCand_Charge;
  bool bCand_NotUseOppositeCharge;
  int bCand_im;
  int bCand_ie;
  double bCand_ChargeScore;


  TString current_bjetname;

  double jetscore,jetcharge;

  bool mOverPtOnly;
  bool mOverPtBinStudy;
  
  void BinCorrelStudy();
  int GetCutIdx_Pt(const Jet& _this_jet);
  int GetCutIdx_mOverPt(const Jet& _this_jet);
};




#endif

