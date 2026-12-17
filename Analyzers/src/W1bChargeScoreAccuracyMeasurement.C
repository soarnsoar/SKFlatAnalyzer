#include "W1bChargeScoreAccuracyMeasurement.h"

W1bChargeScoreAccuracyMeasurement::W1bChargeScoreAccuracyMeasurement(){
  //runSys=true;
  //jetpog_etabins
  //jetpog_ptbins
}

W1bChargeScoreAccuracyMeasurement::~W1bChargeScoreAccuracyMeasurement(){
  //==== Destructor of this Analyzer

}

void W1bChargeScoreAccuracyMeasurement::initializeAnalyzer(){
  Is2016=DataEra.Contains("2016");
  cout << "[W1bChargeScoreAccuracyMeasurement::initializeAnalyzer]" << endl;
  //W1bChargeScoreAccuracyMeasurement

  if(HasFlag("use_beff")){
    //----use this analyzer specific btag mc eff----//
    //void AnalyzerCore::SetBTagMCEff_Filename(TString _btagmceff_filename)
    //if(!IsDATA) AnalyzerCore::SetBTagMCEff_Filename("W1bChargeScoreAccuracyMeasurement_"+MCSample+".root");
    if(!IsDATA) AnalyzerCore::SetBTagMCEff_Filename("");

  }
  if(HasFlag("use_beff_dasym")){
    //----use this analyzer specific btag mc eff----//
    //void AnalyzerCore::SetBTagMCEff_Filename(TString _btagmceff_filename)
    //if(!IsDATA) AnalyzerCore::SetBTagMCEff_Filename("",true);
    AnalyzerCore::SetBTagMCEff_Filename("TTsemiLepChargeScoreEfficiencyMeasurement_"+MCSample+".root",true,"TTsemiLepChargeScoreEfficiencyMeasurement_HADDED.root");
    use_dasym=true;
  }
  else{
    use_dasym=false;
  }
  JETPUID="";
  if(HasFlag("JETPUID_L")){
    JETPUID="L";
    cout << "Use JETPUID=L " << endl;
  }

  RunBasicObjectOnly=HasFlag("RunBasicObjectOnly");
  
  JHAnalyzerBase::initializeAnalyzer();
  JHAnalyzerBase::SetupSingleLeptonChannel();
  noveto=false;
  if(HasFlag("noveto")){
    noveto=true;
  }
  newlepveto=false;
  if(HasFlag("newlepveto")){
    newlepveto=true;
    noveto=true;
  }  

  
  //Jet Assignment Tool


  Setup_bChargeIDEff("TTsemiLepChargeScoreEfficiencyMeasurement_HADDED.root");
  
  if(HasFlag("bdt2608.2")){
    LoadChargeScoreTool("2608.2","2608.2","2608.2",true);
  }else{
    LoadChargeScoreTool("2608.2","2608.2","2608.2",true);
  }
}


void W1bChargeScoreAccuracyMeasurement::SetMuon(const Muon& _l1){
  mu1=_l1;
}

bool W1bChargeScoreAccuracyMeasurement::CheckIsMuonChannel(){
  if (!ev.PassTrigger(MuonTriggerNames)) return 0;

  //vector<Muon> v_muon;
  vector<int> v_muonidx;

  //v_muon=noveto ? GetSingleMuRecoNoVeto(TriggerSafeCut_muon1) : GetSingleMuReco(TriggerSafeCut_muon1);
  //vector<Electron> JHAnalyzerBase::GetSingleElReco(double ptmin, double etacut, double ptveto, double ptveto2, double etacut2){//ptveto2 and etacut2 -->for add. muon

  v_muonidx=noveto ? GetSingleMuRecoNoVetoIdx(TriggerSafeCut_muon1) : GetSingleMuRecoIdx(TriggerSafeCut_muon1);
  
  if( v_muonidx.size()<1) return 0;
  SetMuon(AllMuons[v_muonidx[0]]);
  v_tightmuonidx={v_muonidx[0]};

  return 1;
}  

void W1bChargeScoreAccuracyMeasurement::SetElectron(const Electron& _l1){
  el1=_l1;
}


bool W1bChargeScoreAccuracyMeasurement::CheckIsElectronChannel(){
  if (!ev.PassTrigger(ElectronTriggerNames)) return 0;
  bool isElectronData = DataStream.Contains("EG")||DataStream.Contains("Electron");
  if ( IsDATA && isElectronData && ev.PassTrigger(MuonTriggerNames)) return 0; // to avoid double count
  //vector<Electron> v_electron;
  vector<int> v_electronidx;
  //vector<int> v_electronidx=GetIdxDiElReco(TriggerSafeCut_electron1, TriggerSafeCut_electron2);
  
  //v_electron=noveto ? GetSingleElRecoNoVeto(TriggerSafeCut_electron1) : GetSingleElReco(TriggerSafeCut_electron1);
  v_electronidx=noveto ? GetSingleElRecoNoVetoIdx(TriggerSafeCut_electron1) : GetSingleElRecoIdx(TriggerSafeCut_electron1);
  
  if( v_electronidx.size()<1) return 0;
  //SetElectronIdx(v_electronidx[0],v_electronidx[1]);
  //SetElectron(v_electron[0]);
  SetElectron(AllElectrons[v_electronidx[0]]);
  v_tightelectronidx={v_electronidx[0]};
  return 1;
}  

void W1bChargeScoreAccuracyMeasurement::SetEventWeight(){
  weight=1;
  if(IsDATA) return;
  weight=MCweight()*ev.GetTriggerLumi("Full")*GetPileUpWeight(nPileUp,0)*GetPrefireWeight(0)*weakweight*z0weight*topptweight*btagsf*jetpuidsf;
  //Muon
  if(IsMuonChannel){
    weight*=w_MuonID[0][0]*w_MuonRECO[0][0]*w_MuonTrk[0][0]*w_MuonTrigger[0][0];//im goona use r_
  }
  else if(IsElectronChannel){
    weight*=w_ElectronID[0][0]*w_ElectronRECO[0][0]*w_ElectronTrigger[0][0];
  }
  
}

void W1bChargeScoreAccuracyMeasurement::RunReco(){

  IsMuonChannel=false;
  IsElectronChannel=false;

  v_tightmuonidx.clear();
  v_tightelectronidx.clear();
  
  IsMuonChannel=CheckIsMuonChannel();
  if(!IsMuonChannel) IsElectronChannel=CheckIsElectronChannel();





  LepCh="";
  if(IsMuonChannel){
    vtW=GetTransverseVector(mu1)+CurrentMET;
    LepCh="Muon";
    l1=mu1;
  }
  else if(IsElectronChannel){
    vtW=GetTransverseVector(el1)+CurrentMET;
    LepCh="Electron";
    l1=el1;
  }  

  else{
    return;
  }

  //---if this job is for btag mc eff measure, measure eff. before getjets



  LepSign= l1.Charge() > 0 ? "Plus" : "Minus";
  //----Jet---//
  v_tightlep={l1};
  v_tightjet=GetTightJet(v_tightlep,30,jetetacut,"tightLepVeto",JETPUID,true);

  SetEventWeight();

  FillHistEvent("1Lepton");


  v_bjetidx=GetBJetIdx(v_tightjet);
  nbjet=v_bjetidx.size();

  W_mT= sqrt(2. * l1.Pt() * CurrentMET.Pt()* (1. - cos(l1.DeltaPhi(CurrentMET))));

  if(v_tightjet.size()==1) FillHistEvent("1Lepton_Only1jet");
  if(nbjet !=1) return;
  FillHistEvent("1Lepton_Only1btag");

  if(v_tightjet.size()!=1) return;
  FillHistEvent("1Lepton_Only1btag_Only1Jet");
  //---W
  
  if(W_mT < 55.) return;
  FillHistEvent("1Lepton_Only1btag_Only1Jet_WmT55");
  //MET
  if(CurrentMET.Pt()<30.) return;
  FillHistEvent("1Lepton_Only1btag_Only1Jet_WmT55_MET30");
  //--Now Objects are ready--//


  

  Run();

}
void W1bChargeScoreAccuracyMeasurement::FillHistEvent(TString cutname){
  FillHist(cutname+"/MET", CurrentMET.Pt(),weight,100,0,200);
  FillHist(cutname+"/njet", v_tightjet.size(),weight,10,0,10);
  FillHist(cutname+"/nbjet", v_bjetidx.size(),weight,10,0,10);
  FillHist(cutname+"/W_mT", W_mT,weight,100,0,200);
  FillHist(cutname+"/pt_l1", l1.Pt(),weight,100,0,200);
  if(v_tightjet.size()>0){
    FillHist(cutname+"/pt_j1", v_tightjet[0].Pt(),weight,100,0,200);
  }
}

void W1bChargeScoreAccuracyMeasurement::Run(){
  if(newlepveto){
    bool HasAddLep=HasVetoLepton_NotTightLeps_NotWithinJets(v_tightmuonidx,v_tightelectronidx ,&v_tightjet[v_bjetidx[0]]);
    if(HasAddLep) return;
  }


  if(measure_bchargeeff){
    MeasureMC_bChargeIDEff({v_tightjet[0]});
    return;
  }


  if(measure_bchargeacc){
    MeasureMC_bChargeAcc({v_tightjet[0]});
    return;
  }

  
  RunBJet("WJet_1btag",0);

}




void W1bChargeScoreAccuracyMeasurement::RunBJet(TString bjetname, int bjetidx){
  
  if(!IsDATA){
    TString psuffix="";
    ///---                                                                                                                                                                                                
    bool PromptContam=false;
    bool HadronOthers=false;
    TString PartonSuffix="";
    if(HasPromptLepWithinJet(v_tightjet[bjetidx])){
      //p="_PromptContam";                                                                                                                                                                                
      PromptContam=true;
    }
    if(PromptContam){
      psuffix="PromptContam";
    }else{
      psuffix=JetFlavourSuffix(v_tightjet[bjetidx]);
    }
    
    
    ProcessName=MCSample+"_"+psuffix;
    if(MCSample.Contains("QCD_bEnriched")) ProcessName="QCD_bEnriched_"+psuffix;
    if(MCSample.Contains("ZZ_pythia") || MCSample.Contains("WZ_pythia") || MCSample.Contains("WW_pythia") ) ProcessName="VV_"+psuffix;
    if(IsDYSample) ProcessName="DY_"+psuffix;
  }
  
  
  
  


  if(!runSys){
    FillHistBJet("Lepton"+LepSign+"_"+bjetname,           bjetidx);
  }
  
  
  //Count SLT leptons//
  jetscore=-9999;
  jetcharge=-9999;
  //-----One of the followings is the charge that we gonna choose-----//
  //muH, muL
  //eH, eL
  //jetH
  //jetOthers
  //---Lepton Charge case --//
  Muon* muonHigh;
  Muon* muonLow;

  int n_muonHigh=0;
  int n_muonLow=0;

  double muonHigh_score=-999.;
  double muonLow_score=-999.;

  Electron* electronHigh;
  Electron* electronLow;

  int n_electronHigh=0;
  int n_electronLow=0;

  double electronHigh_score=-999.;
  double electronLow_score=-999.;

  //float measured_charge=0;

  for(auto& muon : AllMuons){
    if(muon.Pt() < 5.) continue;
    if(muon.DeltaR(v_tightjet[bjetidx]) > 0.4) continue;
    bool isGlobalMuon__OR__isTrackerMuon= muon.IsType(Muon::GlobalMuon) || muon.IsType(Muon::TrackerMuon);
    if(!isGlobalMuon__OR__isTrackerMuon) continue;
    
    SetMuonChargeScore(muon,v_tightjet[bjetidx]);
    double this_muon_score=GetMuonChargeScore();
    int this_muon_coeff=GetMuonChargeScoreCoeff();// if pass HighCut -> +1 // if pass LowCut -> -1
    if(this_muon_coeff==1){
      muonHigh=&muon;
      n_muonHigh+=1;
      muonHigh_score=this_muon_score;
    }else if(this_muon_coeff==-1){
      muonLow=&muon;
      n_muonLow+=1;
      muonLow_score=this_muon_score;
    }

    
  }//[end muon for loop]

  for(auto& electron : AllElectrons){
    if(electron.Pt() < 5.) continue;
    if(electron.DeltaR(v_tightjet[bjetidx]) > 0.4) continue;
    if(!electron.IsGsfCtfScPixChargeConsistent()) continue;
    if(!electron.PassConversionVeto()) continue;
    //if(electron.RelIso() > 10.) continue;
    if(electron.NMissingHits() >1) continue;
    
    
    SetElectronChargeScore(electron,v_tightjet[bjetidx]);
    double this_electron_score=GetElectronChargeScore();
    int this_electron_coeff=GetElectronChargeScoreCoeff();// if pass HighCut -> +1 // if pass LowCut -> -1
    if(this_electron_coeff==1){
      electronHigh=&electron;
      n_electronHigh+=1;
      electronHigh_score=this_electron_score;
    }else if(this_electron_coeff==-1){
      electronLow=&electron;
      n_electronLow+=1;
      electronLow_score=this_electron_score;
    }

  }//[end electron for loop]
  

  //void W1bChargeScoreAccuracyMeasurement::FillHistBJet(TString cutname, int bjetidx,int bgenidx, TLorentzVector& Tcand){
  ///
  double weight_SLT=1.;
  double weight_orig=weight;
  weight_SLT=Get_SLTEff_Corr({v_tightjet[bjetidx]},{n_muonHigh>0},{n_muonLow>0},{n_electronHigh>0},{n_electronLow>0});
  if(weight_SLT>0)weight*= weight_SLT;

  if(n_muonHigh==1 && n_muonLow==0 && n_electronHigh==0 && n_electronLow==0){
    if(RunOnly && !muHOnly){
      weight=weight_orig;
      return;
    }
    int measured_charge=muonHigh->Charge();
    TString measured_charge_str= measured_charge > 0 ? "Plus" : measured_charge < 0 ? "Minus" : "Zero";
    measured_charge_str="_Measured"+measured_charge_str;
    //double JHAnalyzerBase::Get_SLTEff_Corr(vector<Jet> &_v_Jet, vector<bool> _v_Has_muH, vector<bool> _v_Has_muL, vector<bool> _v_Has_eH, vector<bool> _v_Has_eL){
    
    FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_1muHOnly"+measured_charge_str,           bjetidx);
    
  }
  else if(n_muonHigh==0 && n_muonLow==1 && n_electronHigh==0 && n_electronLow==0){
    if(RunOnly && !muLOnly) {
      weight=weight_orig;
      return;
    }
    int measured_charge= -muonLow->Charge();
    TString measured_charge_str= measured_charge > 0 ? "Plus" : measured_charge < 0 ? "Minus" : "Zero";
    measured_charge_str="_Measured"+measured_charge_str;
    
    FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_1muLOnly"+measured_charge_str,           bjetidx);

    
  }
  else if(n_muonHigh==0 && n_muonLow==0 && n_electronHigh==1 && n_electronLow==0){
    if(RunOnly && !eHOnly){
      weight=weight_orig;
      return;
    }
    int measured_charge= electronHigh->Charge();
    TString measured_charge_str= measured_charge > 0 ? "Plus" : measured_charge < 0 ? "Minus" : "Zero";
    measured_charge_str="_Measured"+measured_charge_str;    
    
    FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_1eHOnly"+measured_charge_str,           bjetidx);

    
  }
  else if(n_muonHigh==0 && n_muonLow==0 && n_electronHigh==0 && n_electronLow==1){
    if(RunOnly && !eLOnly){
      weight=weight_orig;
      return;
    }
    int measured_charge= -electronLow->Charge();
    TString measured_charge_str= measured_charge > 0 ? "Plus" : measured_charge < 0 ? "Minus" : "Zero";
    measured_charge_str="_Measured"+measured_charge_str;    
    FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_1eLOnly"+measured_charge_str,           bjetidx);
    
    
  }  
  if(n_muonHigh==0 && n_muonLow==0 && n_electronHigh==0 && n_electronLow==0){


    SetJetChargeScore(v_tightjet[bjetidx]);
    jetscore=GetJetChargeScore();
    jetcharge=v_tightjet[bjetidx].Charge();
    int measured_charge= jetcharge > 0 ? +1 : jetcharge < 0 ? -1 : 0 ;
    TString measured_charge_str= measured_charge > 0 ? "Plus" : measured_charge < 0 ? "Minus" : "Zero";
    measured_charge_str="_Measured"+measured_charge_str;

    int jetcharge_coeff=GetJetChargeScoreCoeff();
    double weight_HighScoreJet=Get_jHEff_Corr({v_tightjet[bjetidx]},{jetcharge_coeff==1});
    weight*=weight_HighScoreJet;
    if(jetcharge_coeff==1){
      if(RunOnly && !jHOnly){
	weight=weight_orig;
	return;
      }
      FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_NoSL_jH"+measured_charge_str,           bjetidx);
      
      
    }
    else{
      if(RunOnly && !jOthersOnly){
	weight=weight_orig;
	return;
      }
      FillHistBJet("Lepton"+LepSign+"_"+bjetname+"_NoSL_jOthers"+measured_charge_str,           bjetidx);
    }

    //weight=weight/weight_HighScoreJet;
  }//[end] No SLT
  //if(weight_SLT>0)weight= weight/weight_SLT;
  weight=weight_orig;
  return;
}

TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_Pt(const Jet& _this_jet){


  TString ret="";




  double this_bjet_pt=_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";
  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
  }
  else{
    ret="PT0To30";
  }
  return ret;
}
TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_mOverPt(const Jet& _this_jet){
 double this_mOverPt=_this_jet.M()/_this_jet.Pt();
 TString ret="";
 if(this_mOverPt>0.25){
    ret="mOverPt_0p25_Inf";
  }else if(this_mOverPt>0.2){
    ret="mOverPt_0p2_0p25";
  }else if(this_mOverPt>0.15){
    ret="mOverPt_0p15_0p2";
  }else if(this_mOverPt>0.1){
    ret="mOverPt_0p1_0p15";
  }else{
    ret="mOverPt_0_0p1";
  }

  return ret;

}

TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_By__0p15(const Jet& _this_jet){
  

  TString ret="";
  
  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";
  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
  }
  else{
    ret="PT0To30";
  }
  
  if(this_mOverPt < 0.15){
    ret+="__mOverPt_0_0p15";
  }else{
    ret+="__mOverPt_0p15_1";
  }
    
  return ret;
}



TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_No_mOverPtBinning_ForPTOver100(const Jet& _this_jet){
  

  TString ret="";
  
  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  
  //if(this_bjet_pt > 140.){
  //  ret="PT140ToInf";
  //}
  bool IsOver100=0;
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    IsOver100=1;
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";
    IsOver100=1;
  }  
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
  }
  else{
    ret="PT0To30";
  }
  
  if(IsOver100){
    ret+="__mOverPt_0_1";
    return ret;    
  }
  if(this_mOverPt < 0.15){
    ret+="__mOverPt_0_0p15";
  }else{
    ret+="__mOverPt_0p15_1";
  }

    
  return ret;
}


TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_muH(const Jet& _this_jet){
  TString ret="";

  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    for(size_t i = 0 ; i < v_cut_muH_PT140ToInf.size()-1 ; i++){
      double this_cut=v_cut_muH_PT140ToInf[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muH_PT140ToInf[i]+"_"+str_v_cut_muH_PT140ToInf[i+1];
        break;
      }
    }
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";

    for(size_t i = 0 ; i < v_cut_muH_PT100To140.size()-1 ; i++){
      double this_cut=v_cut_muH_PT100To140[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muH_PT100To140[i]+"_"+str_v_cut_muH_PT100To140[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
    for(size_t i = 0 ; i < v_cut_muH_PT70To100.size()-1 ; i++){
      double this_cut=v_cut_muH_PT70To100[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muH_PT70To100[i]+"_"+str_v_cut_muH_PT70To100[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
    for(size_t i = 0 ; i < v_cut_muH_PT50To70.size()-1 ; i++){
      double this_cut=v_cut_muH_PT50To70[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muH_PT50To70[i]+"_"+str_v_cut_muH_PT50To70[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
    for(size_t i = 0 ; i < v_cut_muH_PT30To50.size()-1 ; i++){
      double this_cut=v_cut_muH_PT30To50[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muH_PT30To50[i]+"_"+str_v_cut_muH_PT30To50[i+1];
        break;
      }
    }

  }
  else{
    ret="PT0To30";
  }



  return ret;


}



TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_muL(const Jet& _this_jet){

  TString ret="";

  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    for(size_t i = 0 ; i < v_cut_muL_PT140ToInf.size()-1 ; i++){
      double this_cut=v_cut_muL_PT140ToInf[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muL_PT140ToInf[i]+"_"+str_v_cut_muL_PT140ToInf[i+1];
        break;
      }
    }
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";

    for(size_t i = 0 ; i < v_cut_muL_PT100To140.size()-1 ; i++){
      double this_cut=v_cut_muL_PT100To140[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muL_PT100To140[i]+"_"+str_v_cut_muL_PT100To140[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
    for(size_t i = 0 ; i < v_cut_muL_PT70To100.size()-1 ; i++){
      double this_cut=v_cut_muL_PT70To100[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muL_PT70To100[i]+"_"+str_v_cut_muL_PT70To100[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
    for(size_t i = 0 ; i < v_cut_muL_PT50To70.size()-1 ; i++){
      double this_cut=v_cut_muL_PT50To70[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muL_PT50To70[i]+"_"+str_v_cut_muL_PT50To70[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
    for(size_t i = 0 ; i < v_cut_muL_PT30To50.size()-1 ; i++){
      double this_cut=v_cut_muL_PT30To50[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_muL_PT30To50[i]+"_"+str_v_cut_muL_PT30To50[i+1];
        break;
      }
    }

  }
  else{
    ret="PT0To30";
  }



  return ret;
}

TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_eH(const Jet& _this_jet){

  TString ret="";

  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    for(size_t i = 0 ; i < v_cut_eH_PT140ToInf.size()-1 ; i++){
      double this_cut=v_cut_eH_PT140ToInf[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eH_PT140ToInf[i]+"_"+str_v_cut_eH_PT140ToInf[i+1];
        break;
      }
    }
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";

    for(size_t i = 0 ; i < v_cut_eH_PT100To140.size()-1 ; i++){
      double this_cut=v_cut_eH_PT100To140[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eH_PT100To140[i]+"_"+str_v_cut_eH_PT100To140[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
    for(size_t i = 0 ; i < v_cut_eH_PT70To100.size()-1 ; i++){
      double this_cut=v_cut_eH_PT70To100[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eH_PT70To100[i]+"_"+str_v_cut_eH_PT70To100[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
    for(size_t i = 0 ; i < v_cut_eH_PT50To70.size()-1 ; i++){
      double this_cut=v_cut_eH_PT50To70[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eH_PT50To70[i]+"_"+str_v_cut_eH_PT50To70[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
    for(size_t i = 0 ; i < v_cut_eH_PT30To50.size()-1 ; i++){
      double this_cut=v_cut_eH_PT30To50[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eH_PT30To50[i]+"_"+str_v_cut_eH_PT30To50[i+1];
        break;
      }
    }

  }
  else{
    ret="PT0To30";
  }



  return ret;
}

TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_eL(const Jet& _this_jet){

  TString ret="";

  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    for(size_t i = 0 ; i < v_cut_eL_PT140ToInf.size()-1 ; i++){
      double this_cut=v_cut_eL_PT140ToInf[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eL_PT140ToInf[i]+"_"+str_v_cut_eL_PT140ToInf[i+1];
        break;
      }
    }
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";

    for(size_t i = 0 ; i < v_cut_eL_PT100To140.size()-1 ; i++){
      double this_cut=v_cut_eL_PT100To140[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eL_PT100To140[i]+"_"+str_v_cut_eL_PT100To140[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
    for(size_t i = 0 ; i < v_cut_eL_PT70To100.size()-1 ; i++){
      double this_cut=v_cut_eL_PT70To100[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eL_PT70To100[i]+"_"+str_v_cut_eL_PT70To100[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
    for(size_t i = 0 ; i < v_cut_eL_PT50To70.size()-1 ; i++){
      double this_cut=v_cut_eL_PT50To70[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eL_PT50To70[i]+"_"+str_v_cut_eL_PT50To70[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
    for(size_t i = 0 ; i < v_cut_eL_PT30To50.size()-1 ; i++){
      double this_cut=v_cut_eL_PT30To50[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_eL_PT30To50[i]+"_"+str_v_cut_eL_PT30To50[i+1];
        break;
      }
    }

  }
  else{
    ret="PT0To30";
  }



  return ret;
}

TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix_jH(const Jet& _this_jet){

  TString ret="";

  double this_bjet_pt=_this_jet.Pt();
  double this_mOverPt=_this_jet.M()/_this_jet.Pt();
  if(this_bjet_pt > 140.){
    ret="PT140ToInf";
    for(size_t i = 0 ; i < v_cut_jH_PT140ToInf.size()-1 ; i++){
      double this_cut=v_cut_jH_PT140ToInf[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_jH_PT140ToInf[i]+"_"+str_v_cut_jH_PT140ToInf[i+1];
        break;
      }
    }
  }
  else if(this_bjet_pt > 100.){
    ret="PT100To140";

    for(size_t i = 0 ; i < v_cut_jH_PT100To140.size()-1 ; i++){
      double this_cut=v_cut_jH_PT100To140[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_jH_PT100To140[i]+"_"+str_v_cut_jH_PT100To140[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 70.){
    ret="PT70To100";
    for(size_t i = 0 ; i < v_cut_jH_PT70To100.size()-1 ; i++){
      double this_cut=v_cut_jH_PT70To100[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_jH_PT70To100[i]+"_"+str_v_cut_jH_PT70To100[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 50.){
    ret="PT50To70";
    for(size_t i = 0 ; i < v_cut_jH_PT50To70.size()-1 ; i++){
      double this_cut=v_cut_jH_PT50To70[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_jH_PT50To70[i]+"_"+str_v_cut_jH_PT50To70[i+1];
        break;
      }
    }

  }
  else if(this_bjet_pt > 30.){
    ret="PT30To50";
    for(size_t i = 0 ; i < v_cut_jH_PT30To50.size()-1 ; i++){
      double this_cut=v_cut_jH_PT30To50[i+1];
      if(this_mOverPt < this_cut){
        ret+="__mOverPt_"+str_v_cut_jH_PT30To50[i]+"_"+str_v_cut_jH_PT30To50[i+1];
        break;
      }
    }

  }
  else{
    ret="PT0To30";
  }



  return ret;
}


TString W1bChargeScoreAccuracyMeasurement::GetCutSuffix(double this_bjet_pt,double this_bjet_eta,bool ignore_etabin){
  //jetpog_ptbins={20., 30., 50., 70., 100., 140., 200., 300., 600., 1000.}
  TString ret="";
  /*
  if(this_bjet_pt>1000.){
    ret="__PT1000ToInf";
  }
  else if(this_bjet_pt>600.){
    ret="__PT600To1000";
  }
  else if(this_bjet_pt>300.){
    ret="__PT300To600";
  }
  else if(this_bjet_pt>200.){
    ret="__PT200To300";
  }
  else if(this_bjet_pt>140.){
  */
  
  if(this_bjet_pt>140.){
    ret="__PT140ToInf";    
  }
  else if(this_bjet_pt > 100.){
    ret="__PT100To140";
  }
  else if(this_bjet_pt > 70.){
    ret="__PT70To100";
  }
  else if(this_bjet_pt > 50.){
    ret="__PT50To70";
  }
  else if(this_bjet_pt > 30.){
    ret="__PT30To50";
  }
  else{
    ret="__PT0To30";
  }
  if(ignore_etabin){
    return ret;
  }
  //{0.0, 0.8, 1.6, 2., 2.5};

  double this_bjet_aeta=fabs(this_bjet_eta);

  if(this_bjet_aeta > 2.){
    ret+="__Eta2To2p5";
  }
  else if(this_bjet_aeta > 1.6){
    ret+="__Eta1p6To2";
  }
  else if(this_bjet_aeta > 0.8){
    ret+="__Eta0p8To1p6";
  }
  else{
    ret+="__Eta0To0p8";
  }
  
  return ret;
  
}



//---For AN Object section, add MET lep jet bjet distributions are needed.

void W1bChargeScoreAccuracyMeasurement::FillHistOtherObject(TString cutname){
  //if(runSys) return;
  //v_bjetidx
  //l1
  //CurrentMET.Pt()
  //v_tightjet[bjetidx]
  for(auto& this_jet : v_tightjet){
    FillHist(cutname+"/jet_pt", this_jet.Pt(),weight,170,30,200);
    FillHist(cutname+"/jet_eta", this_jet.Eta(),weight,njetpog_etabins,jetpog_etabins);    
  }
  for(auto& this_ibjet : v_bjetidx){
    FillHist(cutname+"/bjet_pt", v_tightjet[this_ibjet].Pt(),weight,170,30,200);
    FillHist(cutname+"/bjet_eta", v_tightjet[this_ibjet].Eta(),weight,njetpog_etabins,jetpog_etabins);    
  }
  
  FillHist(cutname+"/lep_pt", l1.Pt(),weight,200,0,200);
  FillHist(cutname+"/lep_eta", l1.Eta(),weight,50,-2.5,2.5);

  FillHist(cutname+"/met", CurrentMET.Pt(),weight,50,0,200);

  FillHist(cutname+"/nPV",nPV,weight,100,0,100);
}

void W1bChargeScoreAccuracyMeasurement::FillHistBJet(TString cutname, int bjetidx){


  FillHist(cutname+"/Event", 0.5,weight,1,0,1);  


  FillHist(cutname+"/bjet_pt", v_tightjet[bjetidx].Pt(),weight,njetpog_ptbins,jetpog_ptbins);
  FillHist(cutname+"/bjet_eta", v_tightjet[bjetidx].Eta(),weight,njetpog_etabins,jetpog_etabins);

  FillHist(cutname+"/bjet_pt_fine", v_tightjet[bjetidx].Pt(),weight,200,0,200);

  double this_mOverPt=v_tightjet[bjetidx].M()/v_tightjet[bjetidx].Pt();
  FillHist(cutname+"/bjet_mOverPt", this_mOverPt,weight,10,0,1);





}





void W1bChargeScoreAccuracyMeasurement::EventLoop(){
  ProcessName = IsDATA ? "Data" : MCSample;
  RunReco();

}





void W1bChargeScoreAccuracyMeasurement::TruthLoop(){
  if(!IsDATA)GetPromptLepGenIdx();

}

void W1bChargeScoreAccuracyMeasurement::RunLHEinfo(){

  
}
void W1bChargeScoreAccuracyMeasurement::RunGENinfo(){
  

}


