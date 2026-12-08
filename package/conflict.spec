Summary: Filename conflict listing
# $XTermId: conflict.spec,v 1.22 2026/12/08 09:59:47 tom Exp $
Name: conflict
Version: 20261208
Release: 1
License: MIT
Group: Applications/Development
URL: https://invisible-island.net/%{name}
Source0: %{name}-%{version}.tgz
Packager: Thomas Dickey <dickey@invisible-island.net>

%description
Conflict displays conflicting filenames in your execution path.  Unlike
the csh command which, it displays all of  the  (non-alias)  executable
files in your path.

%prep

# no need for debugging symbols...
%define debug_package %{nil}

%setup -q -n %{name}-%{version}

%build

INSTALL_PROGRAM='${INSTALL}' \
%configure \
	--program-prefix=b \
	--target %{_target_platform} \
	--prefix=%{_prefix} \
	--bindir=%{_bindir} \
	--libdir=%{_libdir} \
	--mandir=%{_mandir}

make

%install
[ "$RPM_BUILD_ROOT" != "/" ] && rm -rf $RPM_BUILD_ROOT

make install                    DESTDIR=$RPM_BUILD_ROOT

strip $RPM_BUILD_ROOT%{_bindir}/%{name}

%clean
[ "$RPM_BUILD_ROOT" != "/" ] && rm -rf $RPM_BUILD_ROOT

%files
%defattr(-,root,root)
%{_bindir}/%{name}
%{_mandir}/man1/%{name}.*

%changelog
# each patch should add its ChangeLog entries here

* Tue Dec 08 2026 Thomas E. Dickey
- testing conflict 20261208-1

* Sun Jun 27 2010 Thomas Dickey
- initial version
