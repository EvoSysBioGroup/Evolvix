****************************************************************************************** 
Operating System specific notes on Evolvix
****************************************************************************************** 


Windows 7: Must have VisualStudio installed or else it will not run
------------------------------------------------------------------------------------------

... unless you install Microsoft VisualStudio, which is available for free (see below).

Currently Evolvix is only available in a so called "Debug" version that requires 
the installation of some additional software in order to run. 

You do not need to run this additional software, however, it will install some code
that is currently used by Evolvix, whenever Evolvix is started. So all that is needed
is for this software to be on your machine.  

Details: You need a 64 bit version of Windows 7 with an existing installation of

    "Microsoft VisualStudio Express 2012 for Windows Desktop"
    
which you can get for free from Microsoft at:

    http://www.microsoft.com/en-us/download/details.aspx?id=34673

This download will allow you to install the entry version of their developer tools
and will allow you to use them for 30 days. 

After 30 days the software will demand a registration key if you start it. We are not
sure, whether that will also impact the libraries that are needed for Evolvix to run. 
In any case, the registration is free of charge and you can ask in the course, whether
there are other solutions by then that could be recommended for ensuring that you will
have access to Evolvix. 




MacOSX: Compatibility notice
------------------------------------------------------------------------------------------

This version is currently available in compiled form for

    - Mac OSX 10.9 ("Mavericks")
    - Mac OSX 10.8 ("Mountain Lion")
    - Mac OSX 10.7 ("Lion")
    
Please use the correspondingly compiled version. All are 64 bit versions.
There might be a chance that we will compile this for 

    - Mac OSX 10.6 ("Snow Leopard")
    
If this could be very helpful to you, please contact
the developers and we will see what we can do. 





Linux: Compatibility notice
------------------------------------------------------------------------------------------

This version is currently available in compiled form for  

    - Ubuntu 12.04 LTS ("Precise Pangolin"), 64 bit

We have not yet tested other distributions, but have been told that it runs on

    - Fedora 19, 64 bit

We are interested in making Evolvix compatible with other 
Linux distributions in the future. Eventually we aim to provide 32 bit versions as well,
but for now our code will run on 64 bit computers only.


*32 bit CPUs:* 

If you want to run Evolvix on a 32 bit computer, then 
a virtual machine like `VirtualBox <https://www.virtualbox.org>`_ *may* be able to help you. This will work only for certain 32 bit CPUs with special features that support hardware virtualization. More details are on the web, including:

    - `VirtualBox Manual <https://www.virtualbox.org/manual/ch03.html>`_
    - `Discussions when it didn't work  <https://forums.virtualbox.org/viewtopic.php?f=1&t=46904>`_

However, don't expect any computing speed. Even if your CPU supports this and you can configure your computer to run a 64 bit Linux that can run the 64 bit Evolvix binaries, you still have a 32 bit CPU, which now carries extra weight. This should not be a problem if you do not need much RAM and the simulations end quick enough for you.

