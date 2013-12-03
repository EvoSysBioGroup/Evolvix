#!/usr/bin/Rscript
#THIS IS THE LATEST WORKING VERSION

cat("\n\n*****************\nR-plotting has started ... \n")
#cat("\nSetting directories and Timestamp..\n")
#set directories and Timestamp

TS_Directory  <- commandArgs(TRUE)[1]
PDF_Directory <- commandArgs(TRUE)[2]
DATE_AND_TIME <- commandArgs(TRUE)[3]
Quest_Configuration_File <- paste(dirname(dirname(dirname(TS_Directory))), "Quest.Plot.Configuration.R", sep="/")
cat("    Gathering the Time Series files..\n")
TS.InputFiles <- list.files(TS_Directory, pattern="^TS_.*\\.txt$", full=TRUE)
NumFile <- length(TS.InputFiles)
vec_Time <- rep(NA, 2*NumFile)
vec_Count <- rep(NA, 2*NumFile)
TS.OutputFiles= rep(NA, NumFile)
empty <- matrix(c(0,0),ncol=2)

#PDF Paramaters
PDFWidth <- 3.375
PDFHeight <- 3

#Plot Parameters
PlotMargin <- c(2.4,3.6,2,.5)
PlotAxis <- c(axis.title.position =1.2, axis.y.position =.6, axis.line.position =0)
PlotType <- "b"
LabelSize <- .8
TitleSize <- .9
AxisSize <- .7
Symbol <- 4
SymbolSize <- .4
cat("    Printing Independent Files..\n")
#Printing the Plots with independent Axis
for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
    
    if (grepl( "_PhaseDiagram_", TS.InputFiles[i])) {
        PD_Title <-paste(colnames(Data)[1], "-", colnames(Data)[2], sep= " ")
        TS.OutputFiles[i] = paste(PDF_Directory, "/", "TS_", i-1, "_", PD_Title, ".pdf", sep="")
        pdf(TS.OutputFiles[i], width = PDFWidth, height = PDFHeight)
        par(mar=PlotMargin)
        par(mgp=PlotAxis)
        vec_Time[(2*i-1):(2*i)] <- c(NA,NA)
        vec_Count[(2*i-1):(2*i)] <- c(NA,NA)
        plot(Data, col=i, type="p", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize, lwd=.2,  las= 1)
        title(main=PD_Title, cex.main=TitleSize)
        mtext(colnames(Data)[1],line=2.4, side=2, cex= LabelSize)
        mtext(colnames(Data)[2], side=1, line=1.4, cex= LabelSize)
        lines(Data, type="l", col=i)
    }
    else
    {
        if (grepl( "_Flux_", TS.InputFiles[i])) {
            TS.OutputFiles[i] = paste(PDF_Directory, "/", "TS_", i-1, "_", "Flux_", names(Data[2]), ".pdf", sep="")
        } else {
            TS.OutputFiles[i] = paste(PDF_Directory, "/", "TS_", i-1, "_", "Amount_", names(Data[2]), ".pdf", sep="")
        }
        pdf(TS.OutputFiles[i], width = PDFWidth, height = PDFHeight)
        par(mar=PlotMargin)
        par(mgp=PlotAxis)
        
        if( nrow(Data) > 1){
            vec_Time[(2*i-1):(2*i)] <- c(min(Data[,1]),max(Data[,1]))
            vec_Count[(2*i-1):(2*i)] <- c(min(Data[,2]),max(Data[,2]))
            plot(Data, col=i, type="p", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize, lwd=.2,  las= 1)
        }
        else
        {
            vec_Time[(2*i-1):(2*i)] <- c(NA,NA)
            vec_Count[(2*i-1):(2*i)] <- c(NA,NA)
            plot(empty, col=i, type="p", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize, lwd=.2, las= 1)
        }
        title(main=names(Data[2]), cex.main=TitleSize)
        mtext(colnames(Data)[2],line=2.4, side=2, cex= LabelSize)
        if (grepl( "_Flux_", TS.InputFiles[i])) {
            mtext("Flux", side=3, line=0.05, cex= LabelSize*0.5)
        } else {
            mtext("Amount", side=3, line=0.05, cex= LabelSize*0.5)
        }
        mtext("Time", side=1, line=1.4, cex= LabelSize)
        lines(Data, type="l", col=i)
    }
    
    dev.off()
    
}

# Configure Overview Plot parameters
    # Get limits from data loaded above
    Time_lim <- c(min(vec_Time, na.rm=TRUE), max(vec_Time, na.rm=TRUE))
    Count_lim <- c(min(vec_Count, na.rm=TRUE), max(vec_Count, na.rm=TRUE))
    
    # Axes labels are defined by externally known parameters that can be loaded 
    # the values are overwritten, so that the latest one wins (if available)
        # Define defaults here in case something goes wrong with the loading:
        Evolvix_TimeSeries_Overview_Plot_Title_Main = "TimeSeries Overview"
        Evolvix_TimeSeries_Overview_Plot_Title_Sub = ""
        Evolvix_TimeSeries_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main = 2
        Evolvix_TimeSeries_Overview_Plot_Title_Axis_x = "Time"
        Evolvix_TimeSeries_Overview_Plot_Title_Axis_y = "Parts"
        Evolvix_TimeSeries_Overview_Plot_Type = "b"
        Evolvix_TimeSeries_Overview_Plot_Log = ""

        Evolvix_PhaseDiagram_Overview_Plot_Title_Main = "PhaseDiagram Overview"
        Evolvix_PhaseDiagram_Overview_Plot_Title_Sub = ""
        Evolvix_PhaseDiagram_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main = 2
        Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_x = "Amount of Parts"
        Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_y = "Amount of Parts"
        Evolvix_PhaseDiagram_Overview_Plot_Type = "l"
        Evolvix_PhaseDiagram_Overview_Plot_Log = ""

#        # Load customized Overview plot info (frist current (=script) directory, then UserDirectory
#        PlotConfigurationFiles <- list.files(path = "./script", pattern="^Plot_Configure_.*\\.R$", full.names=TRUE)
#    if (grepl  ("^.*\\Plot_Configure_Time_Series_Overview.R$", PlotConfigurationFiles[1])) {
#        source (PlotConfigurationFiles[1])
#    }
#    if (grepl  ("^.*\\Plot_Configure_PhaseDiagram_Overview.R$", PlotConfigurationFiles[2])) {
#        source (PlotConfigurationFiles[2])
#    }
#
#        PlotConfigurationFiles <- list.files(TS_Directory, pattern="^Plot_Configure_.*$",  full.names=TRUE)
#    if (grepl  ("^.*\\Plot_Configure_Time_Series_Overview.R$", PlotConfigurationFiles[1])) {
#        source (PlotConfigurationFiles[1])
#    }
#    if (grepl  ("^.*\\Plot_Configure_PhaseDiagram_Overview.R$", PlotConfigurationFiles[2])) {
#        source (PlotConfigurationFiles[2])
#    }

# load Quest title configuration from managed script file
print("Attempting to load Quest.Plot.Configuration.R ...")
source(Quest_Configuration_File)
print(Quest_Configuration_File)


#Printing the Plots to the Overview File

cat("    Printing the TimeSeries Overview Plot to the Overview File ...\n")
pdf(paste(PDF_Directory, "/", "TS_Overview", ".pdf", sep=""), width = PDFWidth, height = PDFHeight)
for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
    par(mar=PlotMargin)
    par(mgp=PlotAxis)
    if (grepl( "PhaseDiagram", TS.InputFiles[i]) == FALSE) {
        if( nrow(Data) > 1){
            
            if (i == 1)
            {
                plot(Data, xlim=Time_lim, ylim=Count_lim, log = Evolvix_TimeSeries_Overview_Plot_Log, 
                        type=Evolvix_TimeSeries_Overview_Plot_Type, ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)
                
                title(main=Evolvix_TimeSeries_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_TimeSeries_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
                # plot first dataset
                lines(Data, type=Evolvix_TimeSeries_Overview_Plot_Type, col=i)
            }
            else
            {lines(Data, type=Evolvix_TimeSeries_Overview_Plot_Type, pch=Symbol, cex = SymbolSize, col=i, lwd=.2)
                lines(Data, type="l", col=i)
            }
        }
        else
        {
            if (i == 1)
            {
                plot(empty, xlim=Time_lim, ylim=Count_lim,  log = Evolvix_TimeSeries_Overview_Plot_Log, 
                        type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)
                title(main=Evolvix_TimeSeries_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_TimeSeries_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
                lines(Data, type=Evolvix_TimeSeries_Overview_Plot_Type , col=i)
            }
        }
    }
    else
    {
        if (i == 1)
        {
            plot(empty, xlim=Time_lim, ylim=Count_lim,  log = Evolvix_TimeSeries_Overview_Plot_Log, 
                        type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)
                title(main=Evolvix_TimeSeries_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_TimeSeries_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_TimeSeries_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
            lines(Data, type=Evolvix_TimeSeries_Overview_Plot_Type, col=i)
        }
    }
    
}


cat("    Printing the PhaseDiagram Overview Plot to the Overview File if existent ...\n")
for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
    par(mar=PlotMargin)
    par(mgp=PlotAxis)
    if (grepl( "PhaseDiagram", TS.InputFiles[i]) == TRUE) {
        if( nrow(Data) > 1){
            
            if (i == 1)
            {
                plot(empty,   xlim=Count_lim, ylim=Count_lim,  log = Evolvix_PhaseDiagram_Overview_Plot_Log, 
                        type=Evolvix_PhaseDiagram_Overview_Plot_Type, ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)

                title(main=Evolvix_PhaseDiagram_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_PhaseDiagram_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
                # plot first dataset
                lines(Data, type="l", col=i)
            }
            else
            {lines(Data, type=Evolvix_PhaseDiagram_Overview_Plot_Type, pch=Symbol, cex = SymbolSize, col=i, lwd=.2)
                lines(Data, type="l" , col=i)
            }
        }
        else
        {
            if (i == 1)
            {
                plot(empty, xlim=Count_lim, ylim=Count_lim, log = Evolvix_PhaseDiagram_Overview_Plot_Log, 
                        type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)

                title(main=Evolvix_PhaseDiagram_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_PhaseDiagram_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
                lines(Data, type=Evolvix_PhaseDiagram_Overview_Plot_Type, col=i)
            }
        }
    }
    else
    {
        if (i == 1)
        {
            plot(empty, xlim=Count_lim, ylim=Count_lim, log = Evolvix_PhaseDiagram_Overview_Plot_Log, 
                        type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)

                title(main=Evolvix_PhaseDiagram_Overview_Plot_Title_Main, cex.main=TitleSize)
                
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Sub , 
                         line=0, side=3, cex=TitleSize/Evolvix_PhaseDiagram_Overview_Plot_Title_Sub_as_Size_Fraction_of_Main)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_y , 
                         line=2.4, side=2, cex= LabelSize)
                mtext(   text = Evolvix_PhaseDiagram_Overview_Plot_Title_Axis_x , 
                         line=1.4, side=1, cex= LabelSize)
                
            lines(Data, type=Evolvix_PhaseDiagram_Overview_Plot_Type, col=i)
        }
    }
    
}
# End of PhaseDiagram overview

cat("    Printing the other plots to the Overview File ...\n")


for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
    if (grepl( "PhaseDiagram", TS.InputFiles[i]) == FALSE) {
        Title <- paste(names(Data[2]))
        par(mar=PlotMargin)
        par(mgp=PlotAxis)
        if( nrow(Data) > 1){
            plot(Data, xlim=Time_lim, ylim=Count_lim, type="p", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)
        }
        else
        {
            plot(empty, xlim=Time_lim, ylim=Count_lim, type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i, lwd=.2, las = 1)
        }
        title(main=Title, cex.main=TitleSize)
        if (grepl( "_Flux_", TS.InputFiles[i])) {
            mtext("Flux with Fixed Axis", side=3, line=0.05, cex= LabelSize*0.5)
        } else {
            mtext("Amount with Fixed Axis", side=3, line=0.05, cex= LabelSize*0.5)
        }
        mtext(colnames(Data)[2],line=2.4, side=2, cex= LabelSize)
        mtext("Time", side=1, line=1.4, cex= LabelSize)
        lines(Data, type="l", col=i)
    }
}

for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
    Title <- paste(names(Data[2]))
  	par(mar=PlotMargin)
	par(mgp=PlotAxis)
    if( nrow(Data) > 1){
        plot(Data, col=i, type="p", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize, lwd=.2, las= 1)
    }
    else
    {
        plot(empty, col=i, type="n", ann=FALSE, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize, lwd=.2, las= 1)
    }
    if (grepl( "PhaseDiagram", TS.InputFiles[i]) == FALSE) {
        title(main=Title, cex.main=TitleSize)
        mtext(colnames(Data)[2],line=2.4, side=2, cex= LabelSize)
        if (grepl( "_Flux_", TS.InputFiles[i])) {
            mtext("Flux", side=3, line=0.05, cex= LabelSize*0.5)
        } else {
            mtext("Amount", side=3, line=0.05, cex= LabelSize*0.5)
        }
        mtext("Time", side=1, line=1.4, cex= LabelSize)
        lines(Data, type="l", col=i)
    } else {
        PD_Title <-paste(colnames(Data)[1], "-", colnames(Data)[2], sep= " ")
        title(main=PD_Title, cex.main=TitleSize)
        if (grepl( "_Flux_", TS.InputFiles[i])) {
            mtext("PhaseDiagram of Fluxes", side=3, line=0.05, cex= LabelSize*0.5)
        } else {
            mtext("PhaseDiagram of Amounts", side=3, line=0.05, cex= LabelSize*0.5)
        }
        mtext(colnames(Data)[1],line=2.4, side=2, cex= LabelSize)
        mtext(colnames(Data)[2], side=1, line=1.4, cex= LabelSize)
        lines(Data, type="l", col=i)
    }
}

dev.off()

cat("\nR-plotting has finished ... \n*****************\n\n")

