#!/usr/bin/Rscript
#THIS IS THE LATEST WORKING VERSION

cat("\nSetting directories and Timestamp..\n")
#set directories and Timestamp
Directory <- paste(commandArgs(TRUE)[1], "Most_Recent", sep="/")
#Directory <- paste("/Users/iratxo/Evolvix/Build/Coordinator/bin/Debug","Results_Most_Recent", sep="/")

PDF_Directory <- paste(Directory, "/", "PDFs", sep="")
TS_Directory  <- paste(Directory, "/", "Raw_Time_Series", sep="")
cat("Gathering the Time Series files..\n")
TS.InputFiles <- list.files(TS_Directory, pattern="\\.txt$", full=TRUE)
NumFile <- length(TS.InputFiles)
vec_Time <- rep(NA, 2*NumFile)
vec_Count <- rep(NA, 2*NumFile)
TS.OutputFiles= rep(NA, NumFile)

#PDF Paramaters
PDFWidth <- 3.375
PDFHeight <- 3

#Plot Parameters
PlotMargin <- c(2.2,2.2,2,.5)
PlotAxis <- c(axis.title.position =1.2, axis.label.position =.4, axis.line.position =0)
PlotType <- "o"
LabelSize <- .8
TitleSize <- .8
AxisSize <- .5
Symbol <- 4
SymbolSize <- .5

#Printing the Plots with independent Axis
for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
  	vec_Time[(2*i-1):(2*i)] <- c(min(Data[,1]),max(Data[,1]))
  	vec_Count[(2*i-1):(2*i)] <- c(min(Data[,2]),max(Data[,2]))
  	Title <- paste("TimeSeries ", names(Data[2]), sep="")
  	TS.OutputFiles[i] = paste(PDF_Directory, "/", Title, ".pdf", sep="")
 	pdf(TS.OutputFiles[i], width = PDFWidth, height = PDFHeight)
  	par(mar=PlotMargin)
	par(mgp=PlotAxis)
	plot(Data, main=Title, col=i, type=PlotType, cex.lab=LabelSize, cex.main =TitleSize, cex.axis=AxisSize, pch=Symbol, cex =SymbolSize)
 	dev.off()
}

Time_lim <- c(min(vec_Time), max(vec_Time))
Count_lim <- c(min(vec_Count), max(vec_Count))

#Printing the Plots to the Overview File

pdf(paste(PDF_Directory, "/", "TSC_Overview", ".pdf", sep=""), width = PDFWidth, height = PDFHeight)
for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
  	par(mar=PlotMargin)
	par(mgp=PlotAxis)
	
    if (i == 1)
    {plot(Data, main="TimeSeries Overview", xlim=Time_lim, ylab="Parts", ylim=Count_lim, type=PlotType, cex.lab=LabelSize, cex.main =TitleSize, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i)}
    else
    {lines(Data, type="o", pch=Symbol, cex = SymbolSize, col=i)}
}

for (i in 1:NumFile) {
  	Data <- read.table(TS.InputFiles[i], header=TRUE)
  	Title <- paste("TimeSeries ", names(Data[2]), sep="")
	par(mar=PlotMargin)
	par(mgp=PlotAxis)
  	plot(Data, main=Title, xlim=Time_lim, ylim=Count_lim, type=PlotType, cex.lab=LabelSize, cex.main =TitleSize, cex.axis=AxisSize, pch=Symbol, cex = SymbolSize, col=i)
}

dev.off()

cat("DONE\n")