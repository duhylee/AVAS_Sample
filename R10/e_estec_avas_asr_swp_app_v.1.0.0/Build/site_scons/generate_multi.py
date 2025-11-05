# -*- coding: UTF-8 -*-'
"""
    generate_multi.py

    Tool-specific initialization for build process.

    Copyright (c) 2021 HYUNDAI AUTOEVER Corp.

/*******************************************************************************
**                              Revision History                              **
********************************************************************************
** Revision   Date          By           Description                          **
********************************************************************************
** 2.13.0     23-Jul-2025   SY Han       Jira SWAT-1678, SWAT-1707
** 2.11.1     30-Apr-2025   DH Moon      Jira SWAT-1366, SWAT-1401
** 2.11.0     09-Apr-2025   SY Han       Jira SWAT-322
** 2.10.1     11-Mar-2025   DH Moon      JIRA SWAT-1252
** 2.10.0     02-Mar-2025   DH Moon      JIRA SWAT-1223, SWAT-1230
** 2.9.1      20-Feb-2025   DH Moon      JIRA SWAT-1211, SWAT-1212
** 2.8.0      08-Oct-2024   SY Han       JIRA SWAT-842
** 2.7.0      10-May-2024   SY Han       SWCT-1296: CP44-8262
** 2.6.0      19-Jan-2024   SY Han       Redmine #44564, BUGCLASSIC-671
** 2.5.0      14-Feb-2023   SY Han       Redmine #38421
** 2.4.5      14-Jun-2022   SY Han       Redmine #35684
** 2.4.0      07-16-2020    TK Moon      Redmine #22142
** 2.1.0      21-Dec-2018   TK Moon      Redmine #15255
** 2.0.0      20-Sep-2018   TK Moon      Redmine #14159
*******************************************************************************/
"""
Import('*')

import os
import cdt
import re
import sys
import common
from xml.etree.ElementTree import parse
from collections import OrderedDict

from toolsetHash import ToolsetHash

##################################
# initialize
generated, t_Files, s_Files = [],[],[]
generated_files, expected_files = [], []
err_log_lines = [str(env['COMPILE_RULE'])] 
env['bsw_list'], env['mcal_list'] = [],[]
env['multi_gen_flag'] = False
gen_fbl = False
# additional initial values for tresos MCAL generation
s_File_list, t_File_list = [],[]
mcal_generates, mcal_loads = [],['Resource', 'Os']
mcal_def_tar, mcal_def_der = '', ''
mcal_loads_def = []

miscellaneous_gen = False

# For Post-Build
t_PB_Files, s_PB_Files = [], [] # For Post-Build
s_PB_File_list, t_PB_File_list = [], [] # For Post-Build
pb_mcal_generates, pb_mcal_loads = [],['Resource', 'Os', 'EcuC']
pb_mcal_def_tar, pb_mcal_def_der = '', ''

cdt.CdtProject().set_config_file_variable(env, env['CURRENT_PATH'])
def doOverride() :
    # parse configured folders to override input files for generation
    for p in env['OVERRIDE_DIR']:
        # set files to override if given directory exsits
        if os.path.isdir(p):
            cdt.CdtProject().set_config_file_variable(env, p) # parse all files in a project

doOverride()
if any([x for x in env['COMPILE_RULE'] if re.search('fbl', x, re.I)]):
    gen_fbl = True

multi_module = []
external_module = ""
cmdGenerateProcess = False

# For Post-Build
variant_PB_modules = {}
if env['VARIANT_POST_BUILD'] is True:
    variant_PB_modules = common.getVariantPBModules(env['POST_BUILD_MANAGER_FILE'])    

flag_exist_PB_MCAL_Module = False
def _is_PB_Module(moduleName):
    is_pbm = False
    if env['VARIANT_POST_BUILD'] is True:
        if not variant_PB_modules['ALL'] is None:
            if any(item.lower() == moduleName.lower() for item in variant_PB_modules['ALL']):
                global flag_exist_PB_MCAL_Module
                is_pbm = True
                flag_exist_PB_MCAL_Module = True
    return is_pbm

def generateExternalBswmd(generateXML, command, generated, env) :
    global cmdGenerateProcess
    for g in [x for x in env['GENERATION_LIST'] if not x.values()[0]['isMcal'] and x.values()[0]['used']]:
        moduleName = g.keys()[0]

        if(generateXML == False and 'GenerateAll' not in env['COMPILE_RULE']) :
            #Generate one module. Use external generator or moduleName.bat file
            if any(moduleName in item for item in env['COMPILE_RULE']) :
                cmdGenerateProcess = True
            else :
                continue
        elif g.values()[0]['gen_ext'] == '' or ('B' not in g.values()[0]['def']):
            #Except external bswmd generator, skip this process
            continue

        s_Files = g.values()[0]['src']
        if os.path.exists(env['INT_TEST_DIR']):
            s_Files += g.values()[0]['tsrc']
        m_flag = ''
        ver = ''
        # check if flag array's key value is not empty
        if g.values()[0]['flag'] and g.values()[0]['flag'][0]['k']:
            for f in g.values()[0]['flag']:
                if f['k'] == '-v':
                    ver = f['v']
                    continue
                m_flag = m_flag + ' ' + f['k'] + '  ' + env['files'][f['v']]
        t_Files = []
        
        for x in g.values()[0]['tar']:
            if x.lower().startswith('swcd_'):
                t_file = os.path.join(env['OUTPUTDIR'], 'swcd', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file
                is_swcd_expected = True
            elif x.lower().startswith('bswmd_'):
                t_file = os.path.join(env['OUTPUTDIR'], 'bswmd', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file
                is_bswmd_expected = True
            elif x.endswith('.h'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
            elif x.endswith('Os_Imp_Cfg.850'): # TODO: os imp cfg .850 file is a header??
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
            elif x.lower().split('.')[-1] in env['CSuffixes']:
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
            elif x.endswith('.ld'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
            elif x.endswith('.orti'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'orti', x)])
            elif x.lower().split('.')[-1] in env['MATCH_PATTERN']:
                t_file = os.path.join(env['OUTPUTDIR'], 'xml', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file   

        bsw_def = g.values()[0]['def']
        generator_name = ''
        if 'TRANSFORMER' in bsw_def:
            bsw_def.remove('TRANSFORMER')
            bsw_def.insert(0, env['TRANSFORMER'])
        if g.values()[0]['gen_ext'] !='':
            generator_name = g.values()[0]['gen_ext']
        elif moduleName.lower().startswith(('comxf','e2exf','ethswt')):
            generator_name = moduleName + '.bat' # ComXf and E2EXf file extension is .bat
            if 'TRANSFORMER' in bsw_def:
                bsw_def.remove('TRANSFORMER')
                bsw_def.insert(0, env['TRANSFORMER'])
        else:
            if (moduleName == 'Mem' and '76_pfls' in g.values()[0]['src'][0].lower()):
                generator_name = moduleName + '_76_Pfls.bat'
            elif g.values()[0]['ar44'] == True:
                generator_name = moduleName + '.bat'
            else:
                generator_name = moduleName + '.exe'

        #in case of ar44
        #because these have too many input files
        #it may exceed limitation of cmd line length
        #in case of Rte, it needs all input files list to generate.
        #if g.values()[0]['ar44'] and not moduleName == 'Rte':
        #    s_Files = []
        generateBSW = env.GenerateBSW(
            target=t_Files,
            source=s_Files,
            BSW_GENERATOR=env['files'][generator_name],
            BSWDEFINES=bsw_def,
            BSW_INCLUDE_PATH=g.values()[0]['inc'],
            BSW_FLAGS=m_flag,
            BSW_AR44=g.values()[0]['ar44'],
            FBL=False,
        )
        generated += [generateBSW]
        if(generateXML == True) :
            env.Alias(command, generateBSW)
            env.Clean(command, generateBSW)
        else :
            if 'S' in g.values()[0]['def']:
                env.Alias('Generate' + moduleName + '_S', generateBSW)
                env.Clean('Generate' + moduleName + '_S', generateBSW)
            elif 'B' in g.values()[0]['def']:
                env.Alias('Generate' + moduleName + '_B', generateBSW)
                env.Clean('Generate' + moduleName + '_B', generateBSW)
            else:
                env.Alias('Generate' + moduleName, generateBSW)
                env.Clean('Generate' + moduleName, generateBSW)

        # if BSW_INCLUDE_PATH, set dependcy for each file
        for a_path in g.values()[0]['inc']:
            for root, dirs, files in os.walk(a_path):
                for a_file in files:
                    if a_file.lower().split('.')[-1] in env['MATCH_PATTERN']:
                        env.Depends(generateBSW, os.path.join(root, a_file))

        if moduleName.startswith('PduR') and not ('B' in g.values()[0]['def']):
            _list = common.get_bsw_config_from_arxml(env, env['files']['Ecud_PduR.arxml'])
            t_Files.extend(_list)
        elif moduleName.startswith('Rte'):
            _list = common.get_component_from_arxml(env, env['files']['EcuExtract.arxml'], env['files']['Ecud_Rte.arxml'])
            t_Files.extend(_list)
        env['bsw_list'].extend(t_Files)

    return generated, env

def generateMulti(generateXML, command, generated, env) :
    # Part 2: Generate autron bsw multi modules
    doOverride()
    env['multi_gen_flag'] = True
    multi_module = []
    t_Files = [] # target files list for multi-gen 
    s_Files = [] # source files list for multi-gen

    if (generateXML == True) :
        type_flag = "BSWMD SWCD"
    else :
        type_flag = "CODE BSWMD SWCD"

    for g in env['GENERATION_LIST']:
        if not g.values()[0]['isMcal'] and g.values()[0]['used'] and g.values()[0]['ar44'] == False:
            moduleName = g.keys()[0]

            #Add Bswmd Swcd target files
            if g.values()[0]['gen_ext'] != '' or moduleName == "Os_Common": 
                continue

            #Add Bswmd Swcd source files
            s_Files += g.values()[0]['src']
            if os.path.exists(env['INT_TEST_DIR']):
                s_Files += g.values()[0]['tsrc']

            for x in g.values()[0]['tar']:
                if x.lower().startswith('swcd_'):
                    t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'swcd', x)
                    t_Files.extend([t_file])
                    env['files'][x] = t_file
                    is_swcd_expected = True
                elif x.lower().startswith('bswmd_'):
                    t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'bswmd', x)
                    t_Files.extend([t_file])
                    env['files'][x] = t_file
                    is_bswmd_expected = True

        if not g.values()[0]['isMcal'] and g.values()[0]['used'] and g.values()[0]['ar44'] == True:
            moduleName = g.keys()[0]
            if g.values()[0]['gen_ext'] != '' or moduleName == "Os_Common": 
                continue
            elif moduleName not in multi_module:
                multi_module.append(moduleName)    

            s_Files += g.values()[0]['src']
            if os.path.exists(env['INT_TEST_DIR']):
                s_Files += g.values()[0]['tsrc']

            # Get target file path in project
            if (generateXML == True) :
                for x in g.values()[0]['tar']:
                    if x.lower().startswith('swcd_'):
                        t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'swcd', x)
                        t_Files.extend([t_file])
                        env['files'][x] = t_file
                        is_swcd_expected = True
                    elif x.lower().startswith('bswmd_'):
                        t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'bswmd', x)
                        t_Files.extend([t_file])
                        env['files'][x] = t_file
                        is_bswmd_expected = True
            else :
                for x in g.values()[0]['tar']:
                    if x.lower().startswith('swcd_'):
                        t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'swcd', x)
                        t_Files.extend([t_file])
                        env['files'][x] = t_file
                        is_swcd_expected = True
                    elif x.lower().startswith('bswmd_'):
                        t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'bswmd', x)
                        t_Files.extend([t_file])
                        env['files'][x] = t_file
                        is_bswmd_expected = True
                    elif x.endswith('.h'):
                        t_Files.extend([os.path.join(env['BSW_OUTPUT_DIR'], 'inc', x)])
                    elif x.endswith('Os_Imp_Cfg.850'): # TODO: os imp cfg .850 file is a header??
                        t_Files.extend([os.path.join(env['BSW_OUTPUT_DIR'], 'inc', x)])
                    elif x.lower().split('.')[-1] in env['CSuffixes']:
                        t_Files.extend([os.path.join(env['BSW_OUTPUT_DIR'], 'src', x)])
                    elif x.endswith('.ld'):
                        t_Files.extend([os.path.join(env['BSW_OUTPUT_DIR'], x)])
                    elif x.endswith('.orti'):
                        t_Files.extend([os.path.join(env['BSW_OUTPUT_DIR'], 'orti', x)])
                    elif x.lower().split('.')[-1] in env['MATCH_PATTERN']:
                        t_file = os.path.join(env['BSW_OUTPUT_DIR'], 'xml', x)
                        t_Files.extend([t_file])
                        env['files'][x] = t_file

    # Remove duplicate files for target elements by converting to set
    unique_target_list = list(set(t_Files))

    # Use just Ecud_ files for multi-generate source file list
    s_Files = list(set(s_Files))
    unique_source_list = []
    for file_name in s_Files:
        if 'Ecud' in file_name:
            arxml_file = file_name + '.arxml'
            file_path = os.path.join("Configuration/ECU", arxml_file)
            if os.path.isfile(file_path):
                unique_source_list.append(file_path)

    if multi_module :
        multi_module = " ".join(str(x) for x in multi_module) 
        generateBSW = env.GenerateBSW(
            target = unique_target_list,
            source = unique_source_list,
            MULTI_MODULE = multi_module,
            TYPE_FLAG = type_flag,
        )

        generated += [generateBSW]
        if (generateXML == True) :
            env.Alias(command, generateBSW)
            env.Clean(command, generateBSW)
        else :
            env.Alias('Multi_gen', generateBSW)    
            env.Clean('Multi_gen', generateBSW)

        if moduleName.startswith('PduR') and not ('B' in g.values()[0]['def']):
            _list = common.get_bsw_config_from_arxml(env, env['files']['Ecud_PduR.arxml'])
            unique_target_list.extend(_list)
            
        env['bsw_list'].extend(unique_target_list)

    return generated, env

def generateExternal(generateXML, command, generated, env) :
    env['multi_gen_flag'] = False
    
    doOverride()
    for g in [x for x in env['GENERATION_LIST'] if not x.values()[0]['isMcal'] and x.values()[0]['used'] and x.values()[0]['gen_ext'] != '']:
        moduleName = g.keys()[0]

        if ('B' in g.values()[0]['def']):
            continue

        if (generateXML == True) and ('S' not in g.values()[0]['def']) :
            continue

        moduleName = g.keys()[0]
        s_Files = g.values()[0]['src']
        if os.path.exists(env['INT_TEST_DIR']):
            s_Files += g.values()[0]['tsrc']
        m_flag = ''
        ver = ''

        # check if flag array's key value is not empty
        if g.values()[0]['flag'] and g.values()[0]['flag'][0]['k']:
            for f in g.values()[0]['flag']:
                if f['k'] == '-v':
                    ver = f['v']
                    continue
                m_flag = m_flag + ' ' + f['k'] + '  ' + env['files'][f['v']]
        
        # Get target file path in project             
        t_Files = []
        for x in g.values()[0]['tar']:
            if x.lower().startswith('swcd_'):
                t_file = os.path.join(env['OUTPUTDIR'], 'swcd', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file
                is_swcd_expected = True
            elif x.lower().startswith('bswmd_'):
                t_file = os.path.join(env['OUTPUTDIR'], 'bswmd', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file
                is_bswmd_expected = True
            elif x.endswith('.h'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
            elif x.endswith('Os_Imp_Cfg.850'): # TODO: os imp cfg .850 file is a header??
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
            elif x.lower().split('.')[-1] in env['CSuffixes']:
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
            elif x.endswith('.ld'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
            elif x.endswith('.orti'):
                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'orti', x)])
            elif x.lower().split('.')[-1] in env['MATCH_PATTERN']:
                t_file = os.path.join(env['OUTPUTDIR'], 'xml', x)
                t_Files.extend([t_file])
                env['files'][x] = t_file   
            
        bsw_def = g.values()[0]['def']
        generator_name = ''
        if 'TRANSFORMER' in bsw_def:
            bsw_def.remove('TRANSFORMER')
            bsw_def.insert(0, env['TRANSFORMER'])
        if g.values()[0]['gen_ext'] !='':
            generator_name = g.values()[0]['gen_ext']
        elif moduleName.lower().startswith(('comxf','e2exf','ethswt')):
            generator_name = moduleName + '.bat' # ComXf and E2EXf file extension is .bat
            if 'TRANSFORMER' in bsw_def:
                bsw_def.remove('TRANSFORMER')
                bsw_def.insert(0, env['TRANSFORMER'])
        else:
            if g.values()[0]['ar44'] == True:
                generator_name = moduleName + '.bat'
                multi_module += (moduleName + " ")
            else:
                generator_name = moduleName + '.exe'

        #in case of ar44
        #because these have too many input files
        #it may exceed limitation of cmd line length
        #in case of Rte, it needs all input files list to generate.
        #if g.values()[0]['ar44'] and not moduleName == 'Rte':
        #    s_Files = []

        generateBSW = env.GenerateBSW(
            target=t_Files,
            source=s_Files,
            BSW_GENERATOR=env['files'][generator_name],
            BSWDEFINES=bsw_def,
            BSW_INCLUDE_PATH=g.values()[0]['inc'],
            BSW_FLAGS=m_flag,
            BSW_AR44=g.values()[0]['ar44'],
            FBL=False,
        )

        generated += [generateBSW]
        if (generateXML == True) :
            env.Alias(command, generateBSW)
            env.Clean(command, generateBSW)
        else :
            if 'S' in g.values()[0]['def']:
                env.Alias('Generate' + moduleName + '_S', generateBSW)
                env.Clean('Generate' + moduleName + '_S', generateBSW)
            elif 'B' in g.values()[0]['def']:
                env.Alias('Generate' + moduleName + '_B', generateBSW)
                env.Clean('Generate' + moduleName + '_B', generateBSW)
            else:
                env.Alias('Generate' + moduleName, generateBSW)
                env.Clean('Generate' + moduleName, generateBSW)
        
        # if BSW_INCLUDE_PATH, set dependcy for each file
        for a_path in g.values()[0]['inc']:
            for root, dirs, files in os.walk(a_path):
                for a_file in files:
                    if a_file.lower().split('.')[-1] in env['MATCH_PATTERN']:
                        env.Depends(generateBSW, os.path.join(root, a_file))

        if moduleName.startswith('PduR') and not ('B' in g.values()[0]['def']):
            _list = common.get_bsw_config_from_arxml(env, env['files']['Ecud_PduR.arxml'])
            t_Files.extend(_list)
        elif moduleName.startswith('Rte'):
            _list = common.get_component_from_arxml(env, env['files']['EcuExtract.arxml'], env['files']['Ecud_Rte.arxml'])
            t_Files.extend(_list)
            
        env['bsw_list'].extend(t_Files)

    return generated, env

def generateOsCommon(generated, env) :
    doOverride()
    multi_module = []
    env['multi_gen_flag'] = True
    t_Files = [] # target files list for multi-gen 
    s_Files = [] # source files list for multi-gen

    for g in env['GENERATION_LIST']:
        if not g.values()[0]['isMcal'] and g.values()[0]['used'] and g.values()[0]['ar44'] == True:
            moduleName = g.keys()[0]
            # Temple work (Select specific modules here)
            if (moduleName == "Os_Common") and (moduleName not in multi_module):
                # Changes names for using 1.1.8 fw generator
                if moduleName == "Os_Common":
                    moduleName = "OsCommon"
            else:
                continue
            multi_module.append(moduleName)

            s_Files = g.values()[0]['src']

            # Temple work for Os_Common target files
            if os.path.exists(env['INT_TEST_DIR']):
                s_Files += g.values()[0]['tsrc']

            bsw_def = g.values()[0]['def']
            if g.values()[0]['gen_ext'] != '': 
                continue
            
            # Get target file path in project             
            t_Files = []
            for x in g.values()[0]['tar']:
                if x.lower().startswith('swcd_'):
                    t_file = os.path.join(env['OUTPUTDIR'], 'swcd', x)
                    t_Files.extend([t_file])
                    env['files'][x] = t_file
                    is_swcd_expected = True
                elif x.lower().startswith('bswmd_'):
                    t_file = os.path.join(env['OUTPUTDIR'], 'bswmd', x)
                    t_Files.extend([t_file])
                    env['files'][x] = t_file
                    is_bswmd_expected = True
                elif x.endswith('.h'):
                    t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
                elif x.endswith('Os_Imp_Cfg.850'): # TODO: os imp cfg .850 file is a header??
                    t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
                elif x.lower().split('.')[-1] in env['CSuffixes']:
                    t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                elif x.endswith('.ld'):
                    t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                elif x.endswith('.orti'):
                    t_Files.extend([os.path.join(env['OUTPUTDIR'], 'orti', x)])
                elif x.lower().split('.')[-1] in env['MATCH_PATTERN']:
                    t_file = os.path.join(env['OUTPUTDIR'], 'xml', x)
                    t_Files.extend([t_file])
                    env['files'][x] = t_file
                
    # Remove duplicate files for target elements by converting to set        
    unique_target_list = list(set(t_Files))

    # Use just Ecud_ files for multi-generate source file list
    s_Files = list(set(s_Files))
    unique_source_list = []
    for file_name in s_Files:
        if 'Ecud' in file_name:
            arxml_file = file_name + '.arxml'
            file_path = os.path.join("Configuration/ECU", arxml_file)
            if os.path.isfile(file_path):
                        unique_source_list.append(file_path)

    if multi_module :
        generateBSW = env.GenerateBSW(
        target = unique_target_list, 
            source = unique_source_list,
            MULTI_MODULE = multi_module,
            TYPE_FLAG = "CODE BSWMD SWCD",
        )
        generated += [generateBSW]    
        env.Alias('Multi_gen_last', generateBSW)        
        env.Clean('Multi_gen_last', generateBSW)   
        env['bsw_list'].extend(unique_target_list)

    return generated, env

try:
    if not gen_fbl:
        # Generate MCAL Modules #######################################################
        # loop MCAL modules first
        for g in [x for x in env['GENERATION_LIST'] if x.values()[0]['isMcal']]:
            if not g.values()[0]['used']: 
                continue # if module is not used ignore it
            
            env['OUTPUTDIR'] = env['MCAL_OUTPUT_DIR']
            moduleName = g.keys()[0]
            
            if moduleName.lower().endswith('fbl'):
                break # break loop for FBL gen
            
            s_Files = g.values()[0]['src']
            if os.path.exists(env['INT_TEST_DIR']):
                s_Files += g.values()[0]['tsrc']
            t_Files = []
            # for all modules provided by the MCAL vendor
            """ for MCAL generation """
            if env['MCAL_GEN_TYPE'] in ['tresosmcal', 'rh850mcal'] and not moduleName.endswith('Os'):
                if not env['MCU_TYPE'].lower().startswith('tc'):
                    inc_folder = 'include'
                else:
                    inc_folder = 'inc' # Aurix use inc folder name
            else:
                inc_folder = 'inc'
            if not moduleName.endswith('Os'):
                for x in g.values()[0]['tar']:
                    if x.endswith('.h'):
                        if (env['MCAL_GEN_TYPE'] =='vectormcal') or (env['MCAL_GEN_TYPE'] =='rh850mcal' and g.values()[0]['gen_ext'].lower().startswith('dvcfgcmd')) :
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                        else:
                            if _is_PB_Module(moduleName) is True:
                                t_PB_Files.extend([os.path.join(env['OUTPUTDIR'], inc_folder, x)])
                            else:
                                t_Files.extend([os.path.join(env['OUTPUTDIR'], inc_folder, x)])
                    elif x.lower().split('.')[-1] in env['CSuffixes']:
                        if(env['MCAL_GEN_TYPE'] =='vectormcal') or (env['MCAL_GEN_TYPE'] =='rh850mcal' and g.values()[0]['gen_ext'].lower().startswith('dvcfgcmd')) :
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                        else:
                            if _is_PB_Module(moduleName) is True:
                                t_PB_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                            else:
                                t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                    elif not x.endswith('.h') and not x.endswith(tuple(env['CSuffixes'])):
                        if _is_PB_Module(moduleName) is True:
                            t_PB_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                        else:
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                # tresos MCAL must genearte at once
                if env['MCAL_GEN_TYPE'] == 'tresosmcal':
                    mcal_loads.extend([moduleName])
                    pb_mcal_loads.extend([moduleName])
                    s_File_list.extend(s_Files)
                    if _is_PB_Module(moduleName) is True:
                        env['mcal_list'].extend(t_PB_Files)
                        t_PB_File_list.extend(t_PB_Files)
                        pb_mcal_generates.extend([moduleName + g.values()[0]['postfix']])
                        pb_mcal_def_tar = g.values()[0]['mdt']
                        pb_mcal_def_der = g.values()[0]['mdd']
                    else:
                        env['mcal_list'].extend(t_Files)
                        t_File_list.extend(t_Files)
                        mcal_generates.extend([moduleName + g.values()[0]['postfix']])
                        mcal_def_tar = g.values()[0]['mdt']
                        mcal_def_der = g.values()[0]['mdd']
                    
                elif env['MCAL_GEN_TYPE'] == 'rh850mcal':
                    # 35394, 35684
                    if g.values()[0]['gen_ext'].lower().startswith('dvcfgcmd'):
                        if miscellaneous_gen == False:
                            print('Using VectorMCAL')
                            miscellaneous_gen = True
                            gen_dict = {'MCALGENERATOR': env['MCAL_GEN_HOME']}
                            env.Tool('vectormcal', toolpath=[os.path.join(env['BUILD_SCRIPT_DIR'], 'site_tools')], **gen_dict) 
                        
                        env['mcal_list'].extend(t_Files)
                        s_File_list.extend(s_Files)
                        t_File_list.extend(t_Files)
                        mcal_generates.extend([moduleName + g.values()[0]['postfix']])
                        mcal_loads.extend([moduleName])
                        if g.values()[0]['mdt'] == '':
                            print("Please check \"{0}\" configuration, //SCons//Build//Generation//Module//McalDefineTarget".format(moduleName))
                            sys.exit(-1)
                        if g.values()[0]['mdd'] == '':
                            mcal_loads_def.extend(['/'+g.values()[0]['mdt'].replace('\\', '/')+'/'+ moduleName])
                        else:
                            mcal_loads_def.extend(['/'+g.values()[0]['mdt'].replace('\\', '/')+'/'+g.values()[0]['mdd'].replace('\\', '/') +'/'+ moduleName])
                    else:
                        if g.values()[0]['gen_ext'] !='':
                            generator_exec = env['files'][g.values()[0]['gen_ext']]
                        else:
                            generator_exec = env['files'][moduleName + g.values()[0]['postfix'] + '.exe']
                        
                        option_str = ' '.join([f.split('\r')[0] for f in g.values()[0]['opts']])
                        if option_str:
                            generator_name = ''.join(generator_exec.split(os.sep)[-1])
                            module_exec_name = ''
                            if(generator_name.lower().startswith('mcalconfgen')):
                                if option_str.startswith('-m '):
                                    module_exec_name = common.get_option_value(option_str, '-m') + g.values()[0]['postfix'] + '.bat'
                            else:
                                module_exec_name = generator_name.split('.')[0] + g.values()[0]['postfix'] + '.bat'
                            generator_filename = os.path.join(env['MCAL_OUTPUT_DIR'], module_exec_name)
                            
                            if not os.path.exists(env['MCAL_OUTPUT_DIR']):
                                os.makedirs(env['MCAL_OUTPUT_DIR']) # create folder if not
                            
                            new_lines = r'@echo off' + os.linesep
                            new_lines += '{0} {1}'.format(generator_exec, option_str) + r' %*' + os.linesep
                            new_lines += r'exit /B %ERRORLEVEL%' + os.linesep
                            
                            toolsetHash = ToolsetHash(env)
                            if toolsetHash.is_batchfile_needs_update(generator_filename, new_lines, option_str):
                                with open(generator_filename, "wb") as f:
                                    f.write(new_lines)
                                if not toolsetHash.update_batfile_info(generator_filename, option_str):
                                    print("[WARNING] There was a problem updating {0} information.".format(generator_filename))
                            gen_ext_exec_file = generator_exec
                            generator_exec = generator_filename
                        else:
                            gen_ext_exec_file = ''
                        ##
                        generateMCAL = env.Generate_RENESAS_MCAL(
                            target=t_Files,
                            source=s_Files,
                            MCAL_GENERATOR=generator_exec,
                            MCAL_EXT_GENERATOR=gen_ext_exec_file,
                            OUTPUTDIR=env['OUTPUTDIR'],
                            TRANSLATION_TEMPLATE=env['files']['translation_template.trxml']
                        )
                        generated += [generateMCAL]
                        env.Alias('Generate' + moduleName, generateMCAL)
                        env.Clean('Generate' + moduleName, generateMCAL)
                        env.Alias('GenerateMCAL', generateMCAL)
                        env.Clean('GenerateMCAL', generateMCAL)
                        env['mcal_list'].extend(t_Files)
                elif env['MCAL_GEN_TYPE'] == 'c4kmcal':
                    generateMCAL = env.GenerateMCAL(
                        target=t_Files,
                        source=s_Files,
                        MCALLOADS=[moduleName],
                        OUTPUTDIR=env['OUTPUTDIR'],
                    )
                    generated += [generateMCAL]
                    env.Alias('Generate' + moduleName, generateMCAL)
                    env.Clean('Generate' + moduleName, generateMCAL)
                    env.Alias('GenerateMCAL', generateMCAL)
                    env.Clean('GenerateMCAL', generateMCAL)
                    env['mcal_list'].extend(t_Files)
                elif env['MCAL_GEN_TYPE'] == 'vectormcal':
                    env['mcal_list'].extend(t_Files)
                    s_File_list.extend(s_Files)
                    t_File_list.extend(t_Files)
                    mcal_generates.extend([moduleName + g.values()[0]['postfix']])
                    mcal_loads.extend([moduleName])
                    if(g.values()[0]['mdt'] == ''):
                        print("Please check \"{0}\" configuration, //SCons//Build//Generation//Module//McalDefineTarget".format(moduleName))
                        sys.exit(-1)
                    if(g.values()[0]['mdd'] == ''):
                            mcal_loads_def.extend(['/'+g.values()[0]['mdt'].replace('\\', '/')+'/'+ moduleName])
                    else:
                        mcal_loads_def.extend(['/'+g.values()[0]['mdt'].replace('\\', '/')+'/'+g.values()[0]['mdd'].replace('\\', '/') +'/'+ moduleName])
                else:
                    print ("No matching mcal found, Check your generation configs for MCAL module")
                    sys.exit(-1)
            # for nxp(freescale) os
            elif moduleName.endswith('Os') and env['MCU_TYPE'].lower().startswith('mpc560'):
                env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
                for x in g.values()[0]['tar']:
                    if x.endswith('.h'):
                        t_Files.extend([os.path.join(env['OUTPUTDIR'], inc_folder, x)])
                    elif x.lower().split('.')[-1] in env['CSuffixes']:
                        t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                generateBSW = env.GenerateFreescaleOs(
                    target=t_Files,
                    source=s_Files,
                    OS_GENERATOR=env['files']['sg.exe'],
                    INPUT_LINK=env['LINKSCRIPT'],
                    OUTPUTDIRSRC=os.path.join(env['OUTPUTDIR'],'src'),
                    OUTPUTDIRINC=os.path.join(env['OUTPUTDIR'],'inc'),
                )
                generated += [generateBSW]
                env.Alias('GenerateOs', generateBSW)
                env.Clean('GenerateOs', generateBSW)
                env['LINKSCRIPT'] = os.path.join(env['OUTPUTDIR'], env['PROJECT'] + '.ld')
                env['bsw_list'].extend(t_Files)
            elif moduleName.endswith('Os') and env['MCU_TYPE'].lower().startswith('rh850'):
                env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
                for x in g.values()[0]['tar']:
                    if x.endswith('.h'):
                        t_Files.extend([os.path.join(env['OUTPUTDIR'], inc_folder, x)])
                    elif x.lower().split('.')[-1] in env['CSuffixes']:
                        t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                    elif not x.endswith('.h') and not x.endswith(tuple(env['CSuffixes'])):
                        t_Files.extend([os.path.join(env['OUTPUTDIR'], x)])
                generateOs = env.GenerateRenesasOs(
                    target=t_Files,
                    source=s_Files,
                    OS_GENERATOR=env['files']['Os_Configurator.exe']
                )
                generated += [generateOs]
                env.Alias('GenerateOs', generateOs)
                env.Clean('GenerateOs', generateOs)
                env['bsw_list'].extend(t_Files)
        
        # tresos and vector MCAL must generate at once
        if env['MCAL_GEN_TYPE'] == 'tresosmcal' and any([x for x in env['GENERATION_LIST'] if x.values()[0]['isMcal']]):
            # tresos MCAL requires Dem module as mcal load if Ecud_Dem_Mcal is present
            if 'Ecud_Dem_Mcal' in s_File_list:
                mcal_loads.extend(['Dem'])
            # tresos MCAL requires CanIf module as mcal load if Ecud_CanIf is present
            if 'Ecud_CanIf_Mcal' in s_File_list:
                mcal_loads.extend(['CanIf'])
            # tresos MCAL requires FlsLoader module as mcal load if Ecud_FlsLoader is used
            if 'Ecud_FlsLoader' in s_File_list:
                mcal_loads.extend(['FlsLoader'])
            # tresos MCAL requires EcuM module as mcal load if Ecud_Dem_Mcal is present
            if 'Ecud_EcuM_Mcal' in s_File_list:
                mcal_loads.extend(['EcuM'])
            generateMCAL = env.GenerateMCAL(
                target=list(OrderedDict.fromkeys(t_File_list)), # remove duplicates
                source=list(OrderedDict.fromkeys(s_File_list)), # remove duplicates
                MCALDEFINES=[{'target': mcal_def_tar}, {'derivate': mcal_def_der}],
                MCALLOADS=mcal_loads,
                MCALGENERATES=mcal_generates,
                OUTPUTDIR=env['MCAL_OUTPUT_DIR'],
            )
            generated += [generateMCAL]
            env.Alias('GenerateMCAL', generateMCAL)
            env.Clean('GenerateMCAL', generateMCAL)
            env['mcal_list'].extend(t_Files)
            
            # For Post-Build
            if flag_exist_PB_MCAL_Module is True:
                generateMCAL_PB = env.GenerateMCAL_PB(
                    target=list(OrderedDict.fromkeys(t_PB_File_list)), # remove duplicates
                    source=list(OrderedDict.fromkeys(s_File_list)), # remove duplicates
                    PB_MCALDEFINES=[{'target': pb_mcal_def_tar}, {'derivate': pb_mcal_def_der}],
                    PB_MCALLOADS=pb_mcal_loads,
                    PB_MCALGENERATES=pb_mcal_generates,
                    OUTPUTDIR=env['MCAL_OUTPUT_DIR'],
                )
                generated += [generateMCAL_PB]
                env.Alias('GenerateMCAL', generateMCAL_PB)
                env.Clean('GenerateMCAL', generateMCAL_PB)
            
        elif (env['MCAL_GEN_TYPE'] == 'rh850mcal' and miscellaneous_gen == True) and any([x for x in env['GENERATION_LIST'] if x.values()[0]['isMcal']]):
            if(len(mcal_loads_def) == 1):
                mcal_parameter = '-m ' + mcal_loads_def[0]
            else:
                mcal_parameter = '-m \"'
                m_counter = 1
                for m in mcal_loads_def:
                    mcal_parameter = mcal_parameter + m
                    if(m_counter != len(mcal_loads_def)):
                        mcal_parameter += ', '
                    else:
                        mcal_parameter += '\"'
                    m_counter += 1

            generateMCAL = env.GenerateMCAL(
                target=list(OrderedDict.fromkeys(t_File_list)), # remove duplicates
                source=list(OrderedDict.fromkeys(s_File_list)), # remove duplicates
                MCALLOADMODULE=mcal_parameter,
                MCALGENERATES=mcal_generates,
                OUTPUTDIR=env['MCAL_OUTPUT_DIR'],
            )
            generated += [generateMCAL]
            env.Alias('GenerateMCAL', generateMCAL)
            env.Clean('GenerateMCAL', generateMCAL)
            env['mcal_list'].extend(t_Files)
            
        elif (env['MCAL_GEN_TYPE'] == 'vectormcal' ) and any([x for x in env['GENERATION_LIST'] if x.values()[0]['isMcal']]):
            if(len(mcal_loads_def) == 1):
                mcal_parameter = '-m ' + mcal_loads_def[0]
            else:
                mcal_parameter = '-m \"'
                m_counter = 1
                for m in mcal_loads_def:
                    mcal_parameter = mcal_parameter + m
                    if(m_counter != len(mcal_loads_def)):
                        mcal_parameter += ','
                    else:
                        mcal_parameter += '\"'
                    m_counter += 1

            generateMCAL = env.GenerateMCAL(
                target=list(OrderedDict.fromkeys(t_File_list)), # remove duplicates
                source=list(OrderedDict.fromkeys(s_File_list)), # remove duplicates
                MCALLOADMODULE=mcal_parameter,
                MCALGENERATES=mcal_generates,
                OUTPUTDIR=env['MCAL_OUTPUT_DIR'],
            )
            generated += [generateMCAL]
            env.Alias('GenerateMCAL', generateMCAL)
            env.Clean('GenerateMCAL', generateMCAL)
            env['mcal_list'].extend(t_Files)

        command = ' '.join(str(rule) for rule in env['COMPILE_RULE'])
        command_lower = command.lower()

        #generate bswmd and swcd start################################################################################
        if ('generatexml' == command_lower) :
            print("Generate only BSWMD and SWCD")
            # Part 1: Generate External(Crypto) generator BSWMD
            env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
            generated, env = generateExternalBswmd(True, command, generated, env)

            # Part 2: Generate BSW Modules BSWMD & SWCD
            env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
            generated, env = generateMulti(True, command, generated, env)

            # Part 3: External (HwResource.exe OsImp.exe OsProfiler.exe EthDiag.exe Rte.bat) SWCD
            env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
            generated, env = generateExternal(True, command, generated, env)
        #generate bswmd or swcd End################################################################################

        else :
            # Part 1: Using bswmd bat or exe file gen firstly (temple work)
            env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
            generated, env = generateExternalBswmd(False, command, generated, env)

            if not cmdGenerateProcess :
                # Part 2: Generate BSW Modules
                env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
                generated, env = generateMulti(False, command, generated, env)

                # Part 3: External (HwResource.exe OsImp.exe OsProfiler.exe EthDiag.exe Rte.bat)
                env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
                generated, env = generateExternal(False, command, generated, env)

                # Part 4: Mutil-modules (Os_Common)
                env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
                generated, env = generateOsCommon(generated, env)

    # Generate FBL Modules #######################################################
    if gen_fbl:
        for g in [x for x in env['GENERATION_LIST'] if not x.values()[0]['isMcal']]:
            env['OUTPUTDIR'] = env['BSW_OUTPUT_DIR']
            moduleName = g.keys()[0]
            s_Files = g.values()[0]['src']
            if os.path.exists(env['INT_TEST_DIR']):
                s_Files += g.values()[0]['tsrc']
            t_Files = []
            if not g.values()[0]['used']: 
                continue # if module is not used ignore it
            if moduleName.lower().endswith('fbl'):
                xsl_flag = ''
                if g.values()[0]['flag'] and g.values()[0]['flag'][0]['k']:
                    for f in g.values()[0]['flag']:
                        if f['k'] == '-XSL':
                            xsl_flag = env['files'][f['v']]
                # check if FBL module generation is xsl based
                if not xsl_flag == '':
                    # TODO: list size should always equal to 2 for now
                    dir1, dir2 = '', ''
                    if g.values()[0]['def']:
                        dir1 = g.values()[0]['def'][0]
                        dir2 = g.values()[0]['def'][1]
                    for x in g.values()[0]['tar']:
                        if x.endswith('.h'):
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
                        elif x.lower().split('.')[-1] in env['CSuffixes']:
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                    generateFBL = env.GenerateFBL(
                        target=t_Files,
                        source=s_Files,
                        FBL_GENERATOR=os.path.join(env['JAVA_HOME']),
                        DIR1=dir1,
                        DIR2=dir2,
                        FBLXSL=xsl_flag,
                    )
                    generated += [generateFBL]
                    env.Alias('GenerateFBL', generateFBL)
                    env.Clean('GenerateFBL', generateFBL)
                else: # all other FBL module generation
                    f_ext = '.exe'
                    bsw_def = g.values()[0]['def']
                    # set output path accordingly
                    t_name = g.values()[0]['tar'][0]
                    for x in g.values()[0]['tar']:
                        if x.endswith('.h'):
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], 'inc', x)])
                        elif x.lower().split('.')[-1] in env['CSuffixes']:
                            t_Files.extend([os.path.join(env['OUTPUTDIR'], 'src', x)])
                    m_flag = ''
                    # check if flag array's key value is not empty
                    if g.values()[0]['flag'] and g.values()[0]['flag'][0]['k']:
                        for f in g.values()[0]['flag']:
                            m_flag = m_flag + ' ' + f['k'] + '  ' + env['files'][f['v']]
                    generateBSW = env.GenerateBSW(
                        target=t_Files,
                        source=s_Files,
                        BSW_GENERATOR=env['files'][moduleName + f_ext],
                        BSWDEFINES=bsw_def,
                        BSW_INCLUDE_PATH=g.values()[0]['inc'],
                        BSW_FLAGS=m_flag,
                        FBL=True,
                    )
                    generated += [generateBSW]
                    env.Alias('Generate' + moduleName, generateBSW)
                    env.Clean('Generate' + moduleName, generateBSW)
                env['bsw_list'].extend(t_Files)
except NameError as error:
    try: 
        filename = re.search(r'name \'(\w+)\' is not defined', error.message).group(1)
        message = 'If you intended filename(' + filename + "), the file does not exist.(Case-sensitive)"
        print message
    except Exception as e:
        print (e.message)
        raise
    raise
except Exception as e:
    try:
        err_msg = "{0}: Error in line {1}, {2} ".format(e.filename, e.lineno, e.msg)
    except:
        err_msg = e.message
        pass 
    print ("Please check your settings", err_msg)
    sys.exit(-1)

env['bsw_list'] = list(set(sorted(env['bsw_list'])))
env['mcal_list'] = list(set(sorted(env['mcal_list'])))
generated += [env.RemoveTimestamp(generated)]
for gen in generated:
    for g in gen:
        err_log_lines.extend(["\tGenerate files \"{0}\"".format(g.path)])
if gen_fbl:
    env.Alias('GenerateFBL', generated)
    env.Clean('GenerateFBL', env['OUTPUTDIR'])
else:
    env.Alias('GenerateAll', generated)
    env.Clean('GenerateAll', env['BSW_OUTPUT_DIR'] + env['MCAL_OUTPUT_DIR'])

# give init build result to input to set dependencies
if not init_build == None:
    env.Depends(generated, init_build)

if env['SCONS_LOG_FLAG'] == True and len(err_log_lines) > 1:
    common.print_to_log(env, err_log_lines)

""" print expected files not generated """
def _check_for_expected_files(path, gen_list):
    err_log_lines.extend([str(['Expected file check'])])
    suffix_list = env['CSuffixes'] + ['h']
    expected_files = [f.replace('/', os.sep) for f in gen_list if f.split('.')[-1] in suffix_list]
    if not os.path.isdir(path):
        print ("Please do generation first.")
        sys.exit(-1)
    for root, dirs, files in os.walk(path):
        root_dir = os.path.relpath(root, env['CURRENT_PATH'])
        for a_file in files:
            current_file = os.path.join(root_dir, a_file)
            # check only matching suffix
            if current_file.split('.')[-1] in suffix_list:
                generated_files.append(current_file)
                if current_file in expected_files: 
                    expected_files.remove(current_file)
                else: # if expected file does not match
                    print ("More generated file \"{0}\" found for compile".format(current_file))
                    # leave scons_log for other generated files not used for compile
                    err_log_lines.extend(['\tMore generated file for compile: {0}'.format(a_file)])
    
    for f in expected_files:
        print ("Expected file \"{0}\" configured is not generated".format(f))
        err_log_lines.extend(['\tExtra expected file configured: {0}'.format(a_file)])

if any([x for x in env['COMPILE_RULE'] if x.lower().startswith(('build'))]):
    if any([x for x in env['COMPILE_RULE'] if re.search('fbl', x, re.I)]):
        _check_for_expected_files(env['FBL_OUTPUT_DIR'], env['bsw_list'])
    else:
        _check_for_expected_files(env['MCAL_OUTPUT_DIR'], env['mcal_list'])
        _check_for_expected_files(env['BSW_OUTPUT_DIR'], env['bsw_list'])

if 'YML_MODULES' in env:
    yml_file = os.path.join('Build\\','input_files.yml')
    common.change_yml_with_moudule_schema(env, yml_file)

Return ('generated')