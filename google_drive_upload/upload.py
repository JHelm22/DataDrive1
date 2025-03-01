import os
import sys

from googleapiclient.discovery import build
from google.oauth2 import service_account
from googleapiclient.http import MediaFileUpload

class GoogleDriveUploader:
    def __init__(self, service_account_file='datadrivetest-keys.json', parent_folder_id="1wHthLTvb73FBmDt0X7-eZm7t8pM35D6u"):
        self.SCOPES = ['https://www.googleapis.com/auth/drive']
        self.SERVICE_ACCOUNT_FILE = service_account_file
        self.PARENT_FOLDER_ID = parent_folder_id
        self.service = None
        print(f"Initializing uploader with service account file: {service_account_file}")
        print(f"Parent folder ID: {parent_folder_id}")
        self._authenticate()
    
    def _authenticate(self):
        """Authenticate with Google Drive API using service account credentials"""
        try:
            print(f"Checking if service account file exists: {os.path.exists(self.SERVICE_ACCOUNT_FILE)}")
            
            if not os.path.exists(self.SERVICE_ACCOUNT_FILE):
                print(f"ERROR: Service account file not found at {self.SERVICE_ACCOUNT_FILE}")
                print(f"Current working directory: {os.getcwd()}")
                print(f"Files in current directory: {os.listdir('.')}")
                return
                
            creds = service_account.Credentials.from_service_account_file(
                self.SERVICE_ACCOUNT_FILE, scopes=self.SCOPES
            )
            self.service = build('drive', 'v3', credentials=creds)
            print("Authentication successful")
            
            # Test connection
            about = self.service.about().get(fields="user").execute()
            print(f"Connected to Google Drive as: {about['user']['emailAddress']}")
            
        except Exception as e:
            print(f"Authentication failed: {e}")
            import traceback
            traceback.print_exc()
            self.service = None
    
    def upload_file(self, file_path):
        """Upload a single file to Google Drive"""
        if not self.service:
            print("Service not initialized. Cannot upload file.")
            return None
            
        if not os.path.exists(file_path):
            print(f"Error: File not found at {file_path}")
            print(f"Absolute path: {os.path.abspath(file_path)}")
            return None
        
        file_name = os.path.basename(file_path)
        file_size = os.path.getsize(file_path)
        
        print(f"Uploading file: {file_name} ({file_size} bytes)")
        
        file_metadata = {
            'name': file_name
        }
        
        if self.PARENT_FOLDER_ID:
            file_metadata['parents'] = [self.PARENT_FOLDER_ID]
        
        media = MediaFileUpload(
            file_path,
            resumable=True
        )
        
        try:
            file = self.service.files().create(
                body=file_metadata,
                media_body=media,
                fields='id,name,mimeType,size'
            ).execute()
            
            print(f"File '{file_name}' uploaded successfully!")
            print(f"  ID: {file.get('id')}")
            print(f"  Name: {file.get('name')}")
            print(f"  MIME Type: {file.get('mimeType')}")
            print(f"  Size: {file.get('size', 'unknown')} bytes")
            return file.get('id')
        except Exception as e:
            print(f"An error occurred uploading '{file_name}': {e}")
            import traceback
            traceback.print_exc()
            return None
    
    def upload_directory(self, directory_path, recursive=False):
        """Upload all files in a directory to Google Drive"""
        if not self.service:
            print("Service not initialized. Cannot upload files.")
            return {}
        
        print(f"Preparing to upload files from directory: {directory_path}")
        print(f"Recursive mode: {recursive}")
            
        if not os.path.exists(directory_path):
            print(f"Error: Directory not found at {directory_path}")
            print(f"Absolute path: {os.path.abspath(directory_path)}")
            print(f"Current working directory: {os.getcwd()}")
            return {}
            
        if not os.path.isdir(directory_path):
            print(f"Error: {directory_path} is not a directory")
            return {}
        
        uploaded_files = {}
        
        if recursive:
            print("Scanning directory and subdirectories...")
            for root, dirs, files in os.walk(directory_path):
                print(f"Found directory: {root}")
                print(f"  Contains {len(files)} files and {len(dirs)} subdirectories")
                
                for file in files:
                    file_path = os.path.join(root, file)
                    file_id = self.upload_file(file_path)
                    if file_id:
                        uploaded_files[file] = file_id
        else:
            print("Scanning directory (non-recursive)...")
            items = os.listdir(directory_path)
            print(f"Found {len(items)} items in directory")
            
            for item in items:
                item_path = os.path.join(directory_path, item)
                if os.path.isfile(item_path):
                    print(f"Processing file: {item}")
                    file_id = self.upload_file(item_path)
                    if file_id:
                        uploaded_files[item] = file_id
                else:
                    print(f"Skipping subdirectory: {item} (recursive mode is off)")
        
        print(f"Upload summary: {len(uploaded_files)} files uploaded successfully")
        if uploaded_files:
            print("Uploaded files:")
            for filename, file_id in uploaded_files.items():
                print(f"  - {filename}: {file_id}")
        
        return uploaded_files

if __name__ == "__main__":
    print("Starting Google Drive Uploader")
    print(f"Python version: {sys.version}")
    print(f"Current working directory: {os.getcwd()}")
    
    # Check for command line arguments
    if len(sys.argv) > 1:
        directory_path = sys.argv[1]
        print(f"Using directory from command line: {directory_path}")
    else:
        directory_path = "./mock_data"
        print(f"Using default directory: {directory_path}")
    
    uploader = GoogleDriveUploader()
    
    print("\nUploading files from directory...")
    uploader.upload_directory(directory_path)
    
    print("\nScript execution complete")
