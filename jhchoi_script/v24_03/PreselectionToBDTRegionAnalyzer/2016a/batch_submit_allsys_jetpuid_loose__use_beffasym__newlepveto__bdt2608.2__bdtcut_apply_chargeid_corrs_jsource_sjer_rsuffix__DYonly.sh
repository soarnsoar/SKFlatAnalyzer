#PreselectionToBDTRegionAnalyzer
mkdir -p jetpuid_loose_use_beffasym_newlepveto_bdt2608.2_bdtcut_apply_chargeid_corrs_jsource_sjer_rsuffix_syslogs/
#
SKIM="--skim SkimTree_Dilepton_1DeepJetTightWP"
#FLAG="--userflags runSys"
FLAG="--userflags runSys,jetpuid_loose,use_beffasym,newlepveto,bdt2608.2,bdtcut,apply_chargeid_corrs,jsource,sjer,rsuffix"

NMAX="--nmax 400"
MEM="--memory 16000"
YEAR=2016a
SKFlat.py -a PreselectionToBDTRegionAnalyzer  ${SKIM} -l  inputlist_major.txt -n 50 --count 5 -e ${YEAR} $FLAG ${NMAX} ${MEM}&> jetpuid_loose_use_beffasym_newlepveto_bdt2608.2_bdtcut_apply_chargeid_corrs_jsource_sjer_rsuffix_syslogs/major.log&
