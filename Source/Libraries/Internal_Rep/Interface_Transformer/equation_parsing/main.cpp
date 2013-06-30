//
//  main.cpp
//  equation_parsing
//
//  Created by Seth A. Keel on 9/20/12.
//  Copyright (c) 2012 uw-madison. All rights reserved.
//

#include <iostream>
#include <vector>
#include <boost/xpressive/xpressive.hpp>

std::vector<std::string> ParseLawNameList(std::string Law_ParamNameList);

std::vector<std::vector<std::string>> ParseLawParamListTuples(std::string Law_ParamTupleList);

void MatchLawParamNames(
         std::vector<std::string> ParsedLawNameList,
         std::vector<std::vector<std::string>> ParsedTupleList,
         std::vector<unsigned long> UnmatchedLawParamName);

void MatchTupleNames(
                     std::vector<std::vector<std::string>> ParsedTupleList,
                     std::vector<std::string> ParsedLawNameList,
                     std::vector<unsigned long> UnmatchedTupleNames);

std::vector<std::string> ParseLawNameList(std::string Law_ParamNameList);

std::vector<std::vector<std::string>> ParseLawParamListTuples(std::string Law_ParamTupleList);

std::string SubsituteValuesForName(std::string Law_Equation, std::vector<std::vector<std::string>> ParsedTupleList);


int main(int argc, const char * argv[])
{
   std::string Law_ParamNameList = "<substrate><Km><kcat><enzyme>";
   std::string Law_ParamTupleList = "<substrate>gobbledygook{AcetylCoA}<Km>{50}<kcat>{0.5}<enzyme>{HMGSDx}";
   std::string Law_Equation = "<substrate>^2 = 19 * <Km> * sqrt(<kcat>) + pi * <enzyme>";
   std::string NewLawEquation = "";
   
   std::vector<std::string> ParsedLawNameList;
   std::vector<std::vector<std::string>> ParsedTupleList;
   
   //Parse Strings
   ParsedLawNameList = ParseLawNameList(Law_ParamNameList);
   ParsedTupleList   = ParseLawParamListTuples(Law_ParamTupleList);


   std::vector<unsigned long> UnmatchedLawParamNames;
   std::vector<unsigned long> UnmatchedTupleNames;

   //Make sure all IDs in IDList were specified in tupple list
   MatchLawParamNames(ParsedLawNameList, ParsedTupleList, UnmatchedLawParamNames);
   
   //Make sure all IDs in Tuple list are used in IDList
   MatchTupleNames(ParsedTupleList, ParsedLawNameList, UnmatchedTupleNames);

   //Report out if some unmatched param names were found and exit
   if (!UnmatchedLawParamNames.empty())
   {
      std::cout << "\n\nA match was not found for Law ID(s): " << '\n';
      for(unsigned long LawNameListIterator = 0; LawNameListIterator < UnmatchedLawParamNames.size() ; ++LawNameListIterator)
      {
         std::cout << "\t: " << ParsedLawNameList.at(UnmatchedTupleNames.at(LawNameListIterator)) << '\n';
      }
   }
   
   if (!UnmatchedTupleNames.empty())
   {
      std::cout << "\n\nA match was not found for Param Name(s): " << '\n';
      for(unsigned long LawTupleListIterator = 0; LawTupleListIterator < UnmatchedTupleNames.size() ; ++LawTupleListIterator)
      {
         std::cout << "\t: " << ParsedTupleList.at(UnmatchedTupleNames.at(LawTupleListIterator)).at(0) << '\n';
      }
   }
   
   if (!UnmatchedLawParamNames.empty() || !UnmatchedTupleNames.empty())
   {
      exit(-1);
   }
   
   //Substitute associated values into MathFormula where their IDs are
   NewLawEquation = SubsituteValuesForName(Law_Equation,ParsedTupleList);
   
   //Return the modified MathFormula
   std::cout << "\n\nThe original formula:\n" << Law_Equation;
   std::cout << "\n\nThe new formula:\n" << NewLawEquation;
   
   return 0;
}

std::vector<std::vector<std::string>> ParseLawParamListTuples(std::string Law_ParamTupleList)
{
   
   //This function takes a string of parameter tuples in the form of:
   //  <ParameterName> {ActionSpecificValue} <ParameterName> {ActionSpecificValue}
   //and returns a vector of vectors of strings that hold the tuples in pairs.
   
   //The main vector that holds the vectors of strings
   std::vector<std::vector<std::string>> ParamTuplesList;
   
   //A Vector of the name/value pair
   std::vector<std::string> Tuple;
   
   // set the regex for the format of the tuples: <ParameterName>{ParameterValue}
   boost::xpressive::sregex tuple = boost::xpressive::sregex::compile("<(\\S+?)>.*?\\{(\\S+?)\\}");
   
   // for each match, the token iterator should first take the value of
   // the first marked sub-expression followed by the value of the second
   // marked sub-expression
   int const subs[] = { 1, 2 };
   
   boost::xpressive::sregex_token_iterator cur(  Law_ParamTupleList.begin(), Law_ParamTupleList.end(), tuple, subs );
   boost::xpressive::sregex_token_iterator end;
   
   for( ; cur != end; cur++ )
   {
      
      ParamTuplesList.push_back(std::vector<std::string>());
      ParamTuplesList.back().push_back(std::string(*cur));
      ParamTuplesList.back().push_back(std::string(*++cur));
   }
   
   return ParamTuplesList;
}

std::vector<std::string> ParseLawNameList(std::string Law_ParamNameList)
{
   
   //This function takes a string of parameter names in the form of:
   //  <ParameterName><ParameterName><ParameterName><ParameterName>
   //and returns a vector of strings representing individual names.
   
   //The main vector that holds the strings
   std::vector<std::string> ParamNameList;
      
   // set the regex for the format of the tuples: <ParameterName>{ParameterValue}
   boost::xpressive::sregex NameRegex = boost::xpressive::sregex::compile("<(\\S+?)>");
   
   // for each match, the token iterator should first take the value of
   // the first marked sub-expression followed by the value of the second
   // marked sub-expression
   int const subs[] = { 1 };
   
   boost::xpressive::sregex_token_iterator cur(  Law_ParamNameList.begin(), Law_ParamNameList.end(), NameRegex, subs );
   boost::xpressive::sregex_token_iterator end;
   
   for( ; cur != end; ++cur )
   {
      ParamNameList.push_back(std::string(*cur));
   }
   
   return ParamNameList;
}

void MatchLawParamNames(
                        std::vector<std::string> ParsedLawNameList,
                        std::vector<std::vector<std::string>> ParsedTupleList,
                        std::vector<unsigned long> UnmatchedLawParamName)
{
   for(unsigned long LawNameListIterator = 0; LawNameListIterator < ParsedLawNameList.size() ; ++LawNameListIterator)
   {
      bool no_match = true;
      
      for(unsigned long LawTupleListIterator = 0; LawTupleListIterator < ParsedTupleList.size() ; ++LawTupleListIterator)
      {
         if (!ParsedTupleList.at(LawTupleListIterator).at(0).compare(ParsedLawNameList.at(LawNameListIterator)))
         {
            no_match = false;
            LawTupleListIterator = ParsedTupleList.size();
         }
      }
      if (no_match)
      {
         UnmatchedLawParamName.push_back(LawNameListIterator);
      }
   }
}

void MatchTupleNames(
                     std::vector<std::vector<std::string>> ParsedTupleList,
                     std::vector<std::string> ParsedLawNameList,
                     std::vector<unsigned long> UnmatchedTupleNames)
{
   for(unsigned long LawTupleListIterator = 0; LawTupleListIterator < ParsedTupleList.size() ; ++LawTupleListIterator)
   {
      bool no_match = true;
      
      for(unsigned long LawNameListIterator = 0; LawNameListIterator < ParsedLawNameList.size() ; ++LawNameListIterator)
      {
         if (!ParsedTupleList.at(LawTupleListIterator).at(0).compare(ParsedLawNameList.at(LawNameListIterator)))
         {
            no_match = false;
            LawNameListIterator = ParsedLawNameList.size();
         }
      }
      if (no_match)
      {
         UnmatchedTupleNames.push_back(LawTupleListIterator);
      }
   }
}

std::string SubsituteValuesForName(std::string Law_Equation, std::vector<std::vector<std::string>> ParsedTupleList)
{
   std::string TransformedEquation = Law_Equation;
   
   for(unsigned long LawTupleListIterator = 0; LawTupleListIterator < ParsedTupleList.size() ; ++LawTupleListIterator)
   {
      boost::xpressive::sregex ParamNameTag = boost::xpressive::sregex::compile( "<" + ParsedTupleList.at(LawTupleListIterator).at(0) + ">" );
      TransformedEquation = regex_replace( TransformedEquation, ParamNameTag, ParsedTupleList.at(LawTupleListIterator).at(1));
   }
   return TransformedEquation;
}









