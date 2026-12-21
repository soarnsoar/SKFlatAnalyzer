##
#
mkdir -p jetpuid_loose_use_beffasym_newlepveto_bdt2608.2_bdtcut_apply_chargeid_corrs_bPDFsym_logs/
#                                                                                                                                                                                                         
SKIM=""

FLAG="--userflags jetpuid_loose,use_beffasym,newlepveto,bdt2608.2,bdtcut,apply_chargeid_corrs,bPDFsym"

NMAX="--nmax 400"
MEM="--memory 9500"
#YEAR=2016a
YEARS=(
    2016a
    2016b
    2017
    2018
)
for YEAR in ${YEARS[@]};do
    SKFlat.py -a PreselectionToBDTRegionAnalyzer -i DYJets_MG -n 50 --count 3 -e ${YEAR} $FLAG ${NMAX} ${MEM}&> jetpuid_loose_use_beffasym_newlepveto_bdt2608.2_bdtcut_apply_chargeid_corrs_bPDFsym_logs/DYJets_MG_${YEAR}.log&
    SKFlat.py -a PreselectionToBDTRegionAnalyzer -i DYJets -n 50 --count 3 -e ${YEAR} $FLAG ${NMAX} ${MEM}&> jetpuid_loose_use_beffasym_newlepveto_bdt2608.2_bdtcut_apply_chargeid_corrs_bPDFsym_logs/DYJets_MG_${YEAR}.log&
done
