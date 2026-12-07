import glob
def MakeFile(year,dirpath,txtname):
    ##2018/Sample/ForKNU/SkimTree_Dilepton_1DeepJetTightWP_DYJetsToEE_MiNNLO.txt
    txtpath=year+"/Sample/ForKNU/"+txtname
    print(txtpath)
    rootfilelist=glob.glob(dirpath+"/*.root")
    f=open(txtpath,'w')
    for rootfile in rootfilelist:
        f.write(rootfile+"\n")
    f.close()

    #DYJetsToEE_MiNNLO.txt
    #DYJetsToMuMu_MiNNLO.txt




SKIM='SkimTree_Dilepton_1DeepJetTightWP'
dict_txtname={
    'ee':SKIM+"_DYJetsToEE_MiNNLO.txt",
    'mm':SKIM+"_DYJetsToMuMu_MiNNLO.txt",
}

dict_info={
    '2016preVFP':{
        'ee':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344',
        'mm':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016preVFP/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344',
    },
    '2016postVFP':{
        'ee':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016postVFP/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344',
        'mm':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2016postVFP/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToMuMu_M-50_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344'
    },
    '2017':{
        'ee':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2017/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344',
        'mm':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2017/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_06_154344',
    },
    '2018':{
        'ee':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2018/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToEE_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_07_061752',
        'mm':'/pnfs/knu.ac.kr/data/cms/store/user/jhchoi/SKFlat/Run2UltraLegacy_v3/2018/MC_SkimTree_Dilepton_1DeepJetTightWP/DYJetsToMuMu_M-50_massWgtFix_TuneCP5_13TeV-powhegMiNNLO-pythia8-photos/2026_12_07_061752'

    },

}


for year in dict_info:
    for ch in dict_info[year]:
        dirpath=dict_info[year][ch]
        txtname=dict_txtname[ch]
        #def MakeFile(year,dirpath,txtname):
        MakeFile(year,dirpath,txtname)
