/* 
 * File:   Analyzer_CVODE.cpp
 * Author: Owner
 * 
 * Created on July 10, 2012, 10:03 PM
 */

#include "Analyzer_CVODE.h"
#include "Package_CVODE.h"

Analyzer_CVODE::Analyzer_CVODE() {    
    Model_NumberOfParts = 3;
    TimeStop = 4185939893.0;
    TimeInit = 0.0;
    ToleranceRelative = 1.0e-8;
    TimeStep = 0.4;
    
    
    realtype yinit[Model_NumberOfParts];
    yinit[0] = 1.0;
    yinit[1] = 0.0;    
    yinit[2] = 0.0;  
    
    
    realtype abstolv[Model_NumberOfParts];
    abstolv[0] = 1.0e-10;
    abstolv[1] = 1.0e-8;    
    abstolv[2] = 1.0e-6;  
    
    Model_Counts = NULL;
    ToleranceVectorAbsolute = NULL;
    cvode_mem = NULL;
    flag = 0;
   
    
    /*
     *-------------------------------
     * 1. - Set problem Dimensions and Vector for Initial values. 
     *-------------------------------
     */

    
    Model_Counts = N_VMake_Serial(Model_NumberOfParts, yinit);
   // if (check_flag((void *) Model_Counts, "N_VNew_Serial", 0)) return (1);
    
    
    ToleranceVectorAbsolute = N_VMake_Serial(Model_NumberOfParts, abstolv);
   // if (check_flag((void *) ToleranceVectorAbsolute, "N_VNew_Serial", 0)) return (1);


    /* Set the vector absolute tolerance */
    
    /*
     *-------------------------------
     * 2. - Create CVODE object. 
     *-------------------------------
     */

    cvode_mem = CVodeCreate(CV_BDF, CV_NEWTON);
    //flag = check_flag((void *) cvode_mem, "CVodeCreate", 0) ;
    
    /*
     *-------------------------------
     * 3. - Initialize CVODE solver. 
     *-------------------------------
     */

   flag = CVodeInit(cvode_mem, f, TimeInit, Model_Counts);
   // if (check_flag(&flag, "CVodeInit", 1)) return (1);


    /*
     *-------------------------------
     * 4. Specify Integration Tolerances
     *-------------------------------
     */

    /* Call CVodeSVtolerances to specify the scalar relative tolerance
     * and vector absolute tolerances */
    flag = CVodeSVtolerances(cvode_mem, ToleranceRelative, ToleranceVectorAbsolute);
 //   if (check_flag(&flag, "CVodeSVtolerances", 1)) return (1);


    /*
     *-------------------------------
     * 6. Attach linear solver module
     *-------------------------------
     */

    /* Call CVDense to specify the CVDENSE dense linear solver */
    flag = CVDense(cvode_mem, Model_NumberOfParts);
  //  if (check_flag(&flag, "CVDense", 1)) return (1);

    
    /* In loop, call CVode, print results, and test for error.
       Break out of loop when TSTOP preset output times have been reached.  */
    printf(" \n3-species kinetics problem\n\n");


    flag = CVodeSetStopTime(cvode_mem, TimeStop);


    while (1) {
        flag = CVode(cvode_mem, TimeStep, Model_Counts, &Time_Global_Current, CV_ONE_STEP);
        PrintOutput(Time_Global_Current, Ith(Model_Counts, 1), Ith(Model_Counts, 2), Ith(Model_Counts, 3));
        if (flag == CV_TSTOP_RETURN) {
            break;
        }

    }

    /* Print some final statistics */
   // PrintFinalStats(cvode_mem);

    /*
     *-------------------------------
     * 9. Clean up
     *-------------------------------
     */

    /* Free y and abstol vectors */
    N_VDestroy_Serial(Model_Counts);
    N_VDestroy_Serial(ToleranceVectorAbsolute);

    /* Free integrator memory */
    CVodeFree(&cvode_mem);

}


/*
 *-------------------------------
 * Functions called by the solver
 *-------------------------------
 */

/*
 * f routine. Compute function f(t,y). 
 */


Analyzer_CVODE::Analyzer_CVODE(const Analyzer_CVODE& orig) {
}

Analyzer_CVODE::~Analyzer_CVODE() {
}

/*
 *-------------------------------
 * Private helper functions
 *-------------------------------
 */

Analyzer_CVODE::PrintOutput(realtype t, realtype y1, realtype y2, realtype y3) {
#if defined(SUNDIALS_EXTENDED_PRECISION)
    printf("At t = %0.4Le      y =%14.6Le  %14.6Le  %14.6Le\n", t, y1, y2, y3);
#elif defined(SUNDIALS_DOUBLE_PRECISION)
    printf("%f,%1f,%f,%f\n", t, y1, y2, y3);
#else
    printf("At t = %0.4e      y =%14.6e  %14.6e  %14.6e\n", t, y1, y2, y3);
#endif

    return;
}

/* 
 * Get and print some final statistics
 */


/*
 * Check function return value...
 *   opt == 0 means SUNDIALS function allocates memory so check if
 *            returned NULL pointer
 *   opt == 1 means SUNDIALS function returns a flag so check if
 *            flag >= 0
 *   opt == 2 means function allocates memory so check if returned
 *            NULL pointer 
 */

Analyzer_CVODE::f(realtype t, N_Vector y, N_Vector ydot, void *user_data) {
    realtype y1, y2, y3, yd1, yd3;

    y1 = Ith(y, 1);
    y2 = Ith(y, 2);
    y3 = Ith(y, 3);

    yd1 = Ith(ydot, 1) = RCONST(-0.04) * y1 + RCONST(1.0e4) * y2*y3;
    yd3 = Ith(ydot, 3) = RCONST(3.0e7) * y2*y2;
    Ith(ydot, 2) = -yd1 - yd3;

    return (0);
}

Analyzer_CVODE::PrintFinalStats(void *cvode_mem) {
    long int nst, nfe, nsetups, nje, nfeLS, nni, ncfn, netf, nge;
    int flag;

    flag = CVodeGetNumSteps(cvode_mem, &nst);
    check_flag(&flag, "CVodeGetNumSteps", 1);
    flag = CVodeGetNumRhsEvals(cvode_mem, &nfe);
    check_flag(&flag, "CVodeGetNumRhsEvals", 1);
    flag = CVodeGetNumLinSolvSetups(cvode_mem, &nsetups);
    check_flag(&flag, "CVodeGetNumLinSolvSetups", 1);
    flag = CVodeGetNumErrTestFails(cvode_mem, &netf);
    check_flag(&flag, "CVodeGetNumErrTestFails", 1);
    flag = CVodeGetNumNonlinSolvIters(cvode_mem, &nni);
    check_flag(&flag, "CVodeGetNumNonlinSolvIters", 1);
    flag = CVodeGetNumNonlinSolvConvFails(cvode_mem, &ncfn);
    check_flag(&flag, "CVodeGetNumNonlinSolvConvFails", 1);

    flag = CVDlsGetNumJacEvals(cvode_mem, &nje);
    check_flag(&flag, "CVDlsGetNumJacEvals", 1);
    flag = CVDlsGetNumRhsEvals(cvode_mem, &nfeLS);
    check_flag(&flag, "CVDlsGetNumRhsEvals", 1);

    flag = CVodeGetNumGEvals(cvode_mem, &nge);
    check_flag(&flag, "CVodeGetNumGEvals", 1);

    printf("\nFinal Statistics:\n");
    printf("NumberOfSteps = %-6ld nfe  = %-6ld nsetups = %-6ld nfeLS = %-6ld nje = %ld\n",
            nst, nfe, nsetups, nfeLS, nje);
    printf("nni = %-6ld ncfn = %-6ld netf = %-6ld nge = %ld\n \n",
            nni, ncfn, netf, nge);
}


Analyzer_CVODE::check_flag(void *flagvalue, char *funcname, int opt) {
    int *errflag;
    /* Check if SUNDIALS function returned NULL pointer - no memory allocated */
    if (opt == 0 && flagvalue == NULL) {


        fprintf(stderr, "\nSUNDIALS_ERROR: %s() failed - returned NULL pointer\n\n",
                funcname);
        return (1);
    }/* Check if flag < 0 */
    else if (opt == 1) {
        errflag = (int *) flagvalue;
        if (*errflag < 0) {


            fprintf(stderr, "\nSUNDIALS_ERROR: %s() failed with flag = %d\n\n",
                    funcname, *errflag);
            return (1);
        }
    }/* Check if function returned NULL pointer - no memory allocated */
    else if (opt == 2 && flagvalue == NULL) {


        fprintf(stderr, "\nMEMORY_ERROR: %s() failed - returned NULL pointer\n\n",
                funcname);
        return (1);
    }

    return (0);
}
